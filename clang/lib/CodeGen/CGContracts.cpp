//===--- CGContracts.cpp - Emit LLVM Code for C++ contracts -----*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// This contains code to emit contract assertions.
//
//===----------------------------------------------------------------------===//

#include "CGCXXABI.h"
#include "CGCall.h"
#include "CGCleanup.h"
#include "CGDebugInfo.h"
#include "CodeGenFunction.h"
#include "CodeGenModule.h"
#include "ConstantEmitter.h"
#include "TargetInfo.h"
#include "clang/AST/Attr.h"
#include "clang/AST/DeclCXX.h"
#include "clang/AST/StmtCXX.h"
#include "clang/Basic/DiagnosticFrontend.h"
#include "clang/Basic/SourceManager.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/StringExtras.h"
#include "llvm/IR/DataLayout.h"
#include "llvm/IR/Intrinsics.h"
#include "llvm/IR/MDBuilder.h"
#include "llvm/IR/Module.h"
#include "llvm/Support/ScopedPrinter.h"
#include <algorithm>
#include <optional>

using namespace clang;
using namespace CodeGen;

constexpr ContractEvaluationSemantic Enforce =
    ContractEvaluationSemantic::Enforce;
constexpr ContractEvaluationSemantic QuickEnforce =
    ContractEvaluationSemantic::QuickEnforce;
constexpr ContractEvaluationSemantic Observe =
    ContractEvaluationSemantic::Observe;
constexpr ContractEvaluationSemantic Ignore =
    ContractEvaluationSemantic::Ignore;
constexpr ContractDetectionMode PredicateFailed =
    ContractDetectionMode::PredicateFailed;

static llvm::Value *emitContractDataBlock(CodeGenFunction &CGF,
                                          const ContractStmt &S,
                                          llvm::Value *BasicBlock);
constexpr ContractDetectionMode ExceptionRaised =
    ContractDetectionMode::ExceptionRaised;

namespace clang::CodeGen {

enum class ContractEmissionStyle {
  /// Emit the contract violation as an inline basic block immediately following
  /// the predicate. The basic block is not shared by other contracts.
  Inline,

  /// Emit a single shared contract violation handler per-function.
  /// This only works when exceptions are disabled, otherwise the violation
  /// handler
  /// may throw from the violation handler.
  Shared
};

struct CurrentContractInfo {

  const ContractStmt *Contract;
  ContractEmissionStyle Style;
  ContractEvaluationSemantic Semantic;

  llvm::BasicBlock *Violation = nullptr;
  llvm::BasicBlock *End = nullptr;

  llvm::Constant *ViolationInfoGV = nullptr;
};

// A contract enforce block is a block used to create and call the violation
// handler for contracts set to 'enforce'. Such contracts never return after
// reporting a violation.
//
// It is used to create a single block per assertion kind that can be used to
// handle all contract violations of that kind in a function.  The kind is part
// of the __cxa violation entry-point name, so a 'pre'/'post' contract must not
// share a block with an 'assert' contract -- otherwise the enforced violation
// would be reported with the wrong kind.
//
// The block is created lazily, and is only created if a contract of the given
// kind is emitted with an enforce semantic.
struct SharedEnforceBlock {
  static SharedEnforceBlock Create(CodeGenFunction &CGF, ContractKind Kind) {
    SharedEnforceBlock This;

    auto SavedIP = CGF.Builder.saveAndClearIP();

    This.Block = CGF.createBasicBlock("contract.violation.handler");
    CGF.Builder.SetInsertPoint(This.Block);
    This.IncomingPHI = CGF.Builder.CreatePHI(CGF.VoidPtrTy, 4);

    CGF.EmitCxaContractViolationCall(Kind, Enforce, PredicateFailed,
                                     This.IncomingPHI);
    CGF.Builder.CreateUnreachable();
    CGF.Builder.ClearInsertionPoint();
    CGF.Builder.restoreIP(SavedIP);

    return This;
  }

  llvm::BasicBlock *Block = nullptr;
  llvm::PHINode *IncomingPHI = nullptr;

private:
  SharedEnforceBlock() = default;
};

static void CreateTrap(CodeGenFunction &CGF) {
  auto &Builder = CGF.Builder;
  llvm::CallInst *TrapCall = CGF.EmitTrapCall(llvm::Intrinsic::trap);
  TrapCall->setDoesNotReturn();
  TrapCall->setDoesNotThrow();
  Builder.CreateUnreachable();
  Builder.ClearInsertionPoint();
}

static llvm::BasicBlock *CreateTrapBlock(CodeGenFunction &CGF) {
  auto &Builder = CGF.Builder;
  CGBuilderTy::InsertPoint SavedIP = Builder.saveAndClearIP();
  // Set up the terminate handler.  This block is inserted at the very
  // end of the function by FinishFunction.
  llvm::BasicBlock *ContractViolationTrapBlock =
      CGF.createBasicBlock("contract.violation.trap.handler");
  Builder.SetInsertPoint(ContractViolationTrapBlock);

  CreateTrap(CGF);

  Builder.restoreIP(SavedIP);
  return ContractViolationTrapBlock;
}

struct SharedTrapBlock {
  static SharedTrapBlock Create(CodeGenFunction &CGF) {
    SharedTrapBlock This;
    This.Block = CreateTrapBlock(CGF);
    return This;
  }

  llvm::BasicBlock *Block = nullptr;

private:
  SharedTrapBlock() = default;
};

struct CGContractData {
  // One shared enforce block per kind of written contract (Pre/Post/Assert),
  // indexed by the ContractKind value, so the enforced-violation handler is
  // reported with the contract's real kind rather than a single hardcoded kind.
  // Implicit checks report through their own entry points and have none.
  static constexpr unsigned NumEnforceBlockKinds = 3;
  std::optional<SharedEnforceBlock> EnforceBlocks[NumEnforceBlockKinds];
  std::optional<SharedTrapBlock> TrapBlock;
  std::optional<CurrentContractInfo> CurContract;

  SharedTrapBlock &GetSharedTrapBlock(CodeGenFunction &CGF) {
    if (!TrapBlock)
      TrapBlock = SharedTrapBlock::Create(CGF);
    return *TrapBlock;
  }

  SharedEnforceBlock &GetSharedEnforceBlock(CodeGenFunction &CGF,
                                            ContractKind Kind) {
    auto Idx = static_cast<unsigned>(Kind);
    assert(Idx < NumEnforceBlockKinds && "unexpected contract kind");
    if (!EnforceBlocks[Idx])
      EnforceBlocks[Idx] = SharedEnforceBlock::Create(CGF, Kind);
    return *EnforceBlocks[Idx];
  }
};

} // namespace clang::CodeGen

CurrentContractInfo *CodeGenFunction::CurContract() {
  return ContractData->CurContract ? &ContractData->CurContract.value()
                                   : nullptr;
}

// Saves and restores the enclosing contract: a contract_assert in a statement
// expression in another contract's predicate is emitted while the outer one
// is current.
namespace {
struct CurrentContractRAII {
  CurrentContractRAII(CodeGenFunction &CGF, CurrentContractInfo CurContract)
      : CGF(CGF), Outer(std::move(CGF.ContractData->CurContract)) {
    CGF.ContractData->CurContract.emplace(std::move(CurContract));
  }
  ~CurrentContractRAII() {
    assert(CGF.ContractData->CurContract);
    CGF.ContractData->CurContract = std::move(Outer);
  }
  CodeGenFunction &CGF;
  std::optional<CurrentContractInfo> Outer;
};
} // namespace

CGContractData *CGContractDataDeleter::Create() { return new CGContractData(); }
void CGContractDataDeleter::operator()(CGContractData *Data) const {
  delete Data;
}

llvm::BasicBlock *
CodeGenFunction::GetSharedContractViolationEnforceBlock(ContractKind Kind,
                                                        bool Create) {
  auto Idx = static_cast<unsigned>(Kind);
  assert(Idx < CGContractData::NumEnforceBlockKinds &&
         "unexpected contract kind");
  if (!ContractData->EnforceBlocks[Idx] && !Create)
    return nullptr;
  return ContractData->GetSharedEnforceBlock(*this, Kind).Block;
}

llvm::BasicBlock *
CodeGenFunction::GetSharedContractViolationTrapBlock(bool Create) {
  if (!ContractData->TrapBlock && !Create)
    return nullptr;
  return ContractData->GetSharedTrapBlock(*this).Block;
}

// -------------------------------------------------------------------
// New ABI: __cxa_contract_violation_* entry points
// -------------------------------------------------------------------

// Map (kind, semantic, mode) to the entry point name string.
static std::string GetCxaEntryPointName(
    ContractKind Kind, ContractEvaluationSemantic Semantic,
    ContractDetectionMode Mode,
    const ContractViolationCallExtras &Extras) {
  const char *KindStr = nullptr;
  switch (Kind) {
  case ContractKind::Pre:
    KindStr = "pre";
    break;
  case ContractKind::Post:
    KindStr = "post";
    break;
  case ContractKind::Assert:
    KindStr = "assert";
    break;
  }
  const char *SemStr;
  switch (Semantic) {
  case Enforce:
    SemStr = "enforce";
    break;
  case Observe:
    SemStr = "observe";
    break;
  default:
    llvm_unreachable("bad semantic for cxa entry point");
  }

  const char *ModeStr = Mode == PredicateFailed ? "pf" : "ex";

  std::string Name = (llvm::Twine("__cxa_contract_violation_") + KindStr +
                      "_" + SemStr + "_" + ModeStr)
                         .str();
  return Name;
}

// Get or create the per-TU descriptor table global constant \p Name.
// Basic layout (3 entries): source_location, comment, message, then one
// pointer-sized field for each of \p ExtraFieldIDs, in order.
// The descriptor table is a packed struct matching __cxa_descriptor_table_t:
//   header (1 byte), num_entries (1 byte), field_ids[N], padding, offsets[N]
static llvm::Constant *
getOrCreateDescriptorTable(CodeGenModule &CGM,
                           StringRef Name = "__clang_contract_desc_basic",
                           ArrayRef<uint8_t> ExtraFieldIDs = {}) {
  // The tables are internal, which getGlobalVariable skips unless asked.
  if (auto *Existing =
          CGM.getModule().getGlobalVariable(Name, /*AllowInternal=*/true))
    return Existing;

  llvm::LLVMContext &LLVMCtx = CGM.getLLVMContext();
  llvm::Type *I8Ty = llvm::Type::getInt8Ty(LLVMCtx);
  llvm::Type *PtrSizeTy = CGM.IntPtrTy;

  // Data block layout (basic, 8 fields):
  //   [0] const void* __descriptor_    (ptr size)
  //   [1] const void* __next_          (ptr size)
  //   [2] const char* __file_          (ptr size)
  //   [3] const char* __function_      (ptr size)
  //   [4] unsigned    __line_          (4 bytes)
  //   [5] unsigned    __column_        (4 bytes)
  //   [6] const char* __comment_       (ptr size)
  //   [7] const char* __message_       (ptr size)
  // followed by the extra fields (ptr size each).

  const llvm::DataLayout &DL = CGM.getModule().getDataLayout();
  unsigned PtrSize = DL.getPointerSize();

  uint64_t OffSrcLoc = 2 * PtrSize;
  uint64_t OffComment = 4 * PtrSize + 8;
  uint64_t OffMessage = 5 * PtrSize + 8;

  SmallVector<uint8_t, 6> FieldIDs;
  SmallVector<uint64_t, 6> Offsets;

  FieldIDs.push_back(0x01);
  Offsets.push_back(OffSrcLoc);
  FieldIDs.push_back(0x02);
  Offsets.push_back(OffComment);
  FieldIDs.push_back(0x03);
  Offsets.push_back(OffMessage);

  // Fields 0-3 are PtrSize each. Fields 4-5 (line, column) are 4 bytes
  // each (8 bytes total). Field 6 onward are PtrSize each.
  // offset(field_i) for i >= 6 = (i - 2) * PtrSize + 8
  unsigned NextField = 8;
  for (uint8_t FieldID : ExtraFieldIDs) {
    FieldIDs.push_back(FieldID);
    Offsets.push_back((NextField - 2) * PtrSize + 8);
    ++NextField;
  }

  unsigned NumEntries = FieldIDs.size();
  uint8_t Header = (1u << 4) | 0x2;

  unsigned HeaderSize = 2 + NumEntries;
  unsigned AlignTo = PtrSize;
  unsigned Padding = (AlignTo - (HeaderSize % AlignTo)) % AlignTo;

  SmallVector<llvm::Type *, 4> ElemTypes;
  unsigned ByteCount = 2 + NumEntries + Padding;
  ElemTypes.push_back(llvm::ArrayType::get(I8Ty, ByteCount));
  ElemTypes.push_back(llvm::ArrayType::get(PtrSizeTy, NumEntries));

  llvm::StructType *DescTy = llvm::StructType::get(LLVMCtx, ElemTypes,
                                                   /*isPacked=*/true);

  SmallVector<llvm::Constant *, 16> HeaderBytes;
  HeaderBytes.push_back(llvm::ConstantInt::get(I8Ty, Header));
  HeaderBytes.push_back(llvm::ConstantInt::get(I8Ty, NumEntries));
  for (uint8_t FID : FieldIDs)
    HeaderBytes.push_back(llvm::ConstantInt::get(I8Ty, FID));
  for (unsigned i = 0; i < Padding; ++i)
    HeaderBytes.push_back(llvm::ConstantInt::get(I8Ty, 0));

  llvm::Constant *HeaderArr = llvm::ConstantArray::get(
      llvm::ArrayType::get(I8Ty, ByteCount), HeaderBytes);

  SmallVector<llvm::Constant *, 6> OffsetConsts;
  for (uint64_t Off : Offsets)
    OffsetConsts.push_back(llvm::ConstantInt::get(PtrSizeTy, Off));

  llvm::Constant *OffsetArr = llvm::ConstantArray::get(
      llvm::ArrayType::get(PtrSizeTy, NumEntries), OffsetConsts);

  llvm::Constant *Init =
      llvm::ConstantStruct::get(DescTy, {HeaderArr, OffsetArr});

  auto *GV =
      new llvm::GlobalVariable(CGM.getModule(), DescTy, /*isConstant=*/true,
                               llvm::GlobalValue::InternalLinkage, Init, Name);
  GV->setUnnamedAddr(llvm::GlobalValue::UnnamedAddr::Global);

  return GV;
}

void CodeGenFunction::EmitCxaContractViolationCall(
    ContractKind Kind, ContractEvaluationSemantic Semantic,
    ContractDetectionMode Mode, llvm::Value *DataBlockPtr,
    ContractViolationCallExtras Extras) {
  bool IsEnforce = isEnforcingContractSemantic(Semantic);

  std::string EntryName = GetCxaEntryPointName(Kind, Semantic, Mode, Extras);

  auto &Ctx = getContext();
  CanQualType ArgTypes[1] = {Ctx.VoidPtrTy};

  const CGFunctionInfo &VFuncInfo =
      CGM.getTypes().arrangeBuiltinFunctionDeclaration(getContext().VoidTy,
                                                       ArgTypes);

  llvm::FunctionType *VFTy = CGM.getTypes().GetFunctionType(VFuncInfo);
  llvm::FunctionCallee VFunc = CGM.CreateRuntimeFunction(VFTy, EntryName);

  // Mark enforce entry points as noreturn.
  if (IsEnforce) {
    if (auto *Fn = dyn_cast<llvm::Function>(VFunc.getCallee()))
      Fn->addFnAttr(llvm::Attribute::NoReturn);
  }

  if (IsEnforce) {
    llvm::Value *Args[1] = {DataBlockPtr};
    EmitNoreturnRuntimeCallOrInvoke(VFunc, Args);
    Builder.ClearInsertionPoint();
  } else {
    CallArgList Args;
    Args.add(RValue::get(DataBlockPtr), getContext().VoidPtrTy);
    EmitCall(VFuncInfo, CGCallee::forDirect(VFunc), ReturnValueSlot(), Args);
  }
}

// Emit the contract expression.
void CodeGenFunction::EmitContractStmt(const ContractStmt &S) {
  EmitContractStmtAsFullStmt(S);
}

// Build a synthetic try/catch whose sole handler is a catch-all with an empty
// body.  The empty bodies are placeholders: this node is only used to drive the
// EH-scope machinery (EnterCXXTryStmt / ExitCXXTryStmtWithCatchIR).  The
// guarded code and the handler body are both emitted as direct IR by the
// caller, so neither the try body nor the catch body of this node is ever
// emitted via EmitStmt -- in particular, the contract statement is never
// re-emitted.
static CXXTryStmt *BuildContractCatchAllTry(SourceLocation Loc,
                                            CodeGenFunction &CGF) {
  auto &Ctx = CGF.getContext();
  auto *CatchBody =
      CompoundStmt::Create(Ctx, {}, FPOptionsOverride(), Loc, Loc);
  auto *Catch =
      new (Ctx) CXXCatchStmt(Loc, /*exDecl=*/nullptr, /*block=*/CatchBody);
  auto *TryBody = CompoundStmt::Create(Ctx, {}, FPOptionsOverride(), Loc, Loc);
  return CXXTryStmt::Create(Ctx, Loc, TryBody, Catch);
}

// Build the violation-info global constant (data block) for a contract, with
// the descriptor-table pointer patched in.  One per data block: the data
// block is uniqued, and every patched copy of it points at the same basic
// descriptor table, so a contract emitted more than once reuses the first
// copy.
static llvm::Constant *
FinishViolationInfo(CodeGenFunction &CGF,
                    UnnamedGlobalConstantDecl *ViolationGV) {
  CodeGenModule &CGM = CGF.CGM;
  llvm::Constant *DataGV =
      CGM.GetAddrOfUnnamedGlobalConstantDecl(ViolationGV, "contract.loc")
          .getPointer();

  if (auto *OrigGV = dyn_cast<llvm::GlobalVariable>(DataGV)) {
    if (llvm::GlobalVariable *Patched = CGM.getModule().getGlobalVariable(
            (OrigGV->getName() + ".patched").str(), /*AllowInternal=*/true))
      return Patched;
    llvm::Constant *DescTable = getOrCreateDescriptorTable(CGM);
    llvm::Constant *OrigInit = OrigGV->getInitializer();
    if (auto *OrigStruct = dyn_cast<llvm::ConstantStruct>(OrigInit)) {
      SmallVector<llvm::Constant *, 8> NewFields;
      for (unsigned i = 0; i < OrigStruct->getNumOperands(); ++i) {
        if (i == 0)
          NewFields.push_back(DescTable);
        else
          NewFields.push_back(OrigStruct->getOperand(i));
      }
      llvm::Constant *NewInit =
          llvm::ConstantStruct::get(OrigStruct->getType(), NewFields);
      auto *PatchedGV = new llvm::GlobalVariable(
          CGM.getModule(), OrigStruct->getType(),
          /*isConstant=*/true, llvm::GlobalValue::InternalLinkage, NewInit,
          OrigGV->getName() + ".patched");
      PatchedGV->setUnnamedAddr(llvm::GlobalValue::UnnamedAddr::Global);
      return PatchedGV;
    }
  }
  return DataGV;
}

static llvm::Constant *BuildContractViolationInfo(CodeGenFunction &CGF,
                                                  const ContractStmt &S) {
  return FinishViolationInfo(
      CGF, CGF.getContext().BuildViolationObject(
               &S, dyn_cast_or_null<FunctionDecl>(CGF.CurFuncDecl)));
}

bool CodeGenModule::checkContractCodeGenABI(const ContractStmt &S) {
  // The evaluation of contract assertions is laid out
  // for the Itanium C++ ABI -- its constructor and destructor variants and
  // its caller-destroyed parameters -- and not yet for the Microsoft one,
  // where every class-type parameter is destroyed in the callee.  The error
  // is given for every assertion that reaches code generation, whatever its
  // semantic, ignore included, although an ignored one generates no check:
  // the scope of the initial implementation is deliberately conservative,
  // and easy to relax once the Microsoft ABI is supported.
  if (getTarget().getCXXABI().isItaniumFamily())
    return true;
  if (ContractsDiagnosedForABI.insert(&S).second)
    getDiags().Report(S.getBeginLoc(), diag::err_contract_codegen_cxx_abi)
        << "Microsoft";
  return false;
}

void CodeGenFunction::EmitContractStmtAsFullStmt(const ContractStmt &S) {
  if (!CGM.checkContractCodeGenABI(S))
    return;
  noteContractEvaluation(S);

  const DeclContext *FnCtx =
      CurFuncDecl ? CurFuncDecl->getDeclContext() : nullptr;
  ContractEvaluationSemantic Semantic = S.ensureRuntimeSemantic(getContext(),
                                                                FnCtx);

  emitCheckForSemantic(S, Semantic);
}

/// Build the per-assertion data block the runtime walks, and return the
/// pointer to hand the entry point: the global block \p BasicBlock, unless
/// the assertion needs one of its own.
static llvm::Value *emitContractDataBlock(CodeGenFunction &CGF,
                                          const ContractStmt &S,
                                          llvm::Value *BasicBlock) {
  return BasicBlock;
}

void CodeGenFunction::emitCheckForSemantic(
    const ContractStmt &S, ContractEvaluationSemantic Semantic) {
  // A semantic that checks nothing emits nothing.
  if (isNonCheckingContractSemantic(Semantic)) {
    return;
  }

  const auto Style = [&]() {
    switch (Semantic) {
    case Enforce: {
      if (!getLangOpts().Exceptions)
        return ContractEmissionStyle::Shared;
    }
      [[fallthrough]];
    case Observe:
      return ContractEmissionStyle::Inline;
    case QuickEnforce:
      return ContractEmissionStyle::Shared;
    case ContractEvaluationSemantic::Ignore:
    case ContractEvaluationSemantic::End:
      llvm_unreachable("unhandled semantic");
    }
    llvm_unreachable("unhandled contract evaluation semantic");
  }();

  auto Violation = [&]() {
    switch (Style) {
    case ContractEmissionStyle::Inline:
      return createBasicBlock("contract.violation");
    case ContractEmissionStyle::Shared:
      assert(Semantic == Enforce || Semantic == QuickEnforce);
      return Semantic == Enforce
                 ? GetSharedContractViolationEnforceBlock(S.getContractKind())
                 : GetSharedContractViolationTrapBlock();
    }
    llvm_unreachable("unhandled contract emission style");
  }();

  llvm::BasicBlock *End = createBasicBlock("contract.end");

  // The violation's data block, with the basic descriptor-table pointer
  // patched in.
  llvm::Constant *ViolationInfo =
      Semantic != ContractEvaluationSemantic::QuickEnforce
          ? BuildContractViolationInfo(*this, S)
          : nullptr;

  CurrentContractInfo CCInfo{};
  CCInfo.Contract = &S;
  CCInfo.Style = Style;
  CCInfo.Semantic = Semantic;
  CCInfo.Violation = Violation;
  CCInfo.End = End;
  CCInfo.ViolationInfoGV = ViolationInfo;
  CurrentContractRAII CurContractRAII(*this, CCInfo);

  llvm::Value *BranchOn;
  bool GuardPredicate = getLangOpts().Exceptions && S.predicateCanThrow();
  if (GuardPredicate) {
    // Base P2900 evaluation_exception: a predicate that itself throws is a
    // violation with detection_mode ExceptionRaised.  Evaluate the predicate
    // inside a synthetic catch-all try (emitting both the guarded predicate and
    // the handler as direct IR), storing the predicate's boolean into a slot
    // pre-initialized to true so that, if it threw, the post-catch load makes
    // the assertion appear failed and falls through to the predicate-false
    // path.
    Address EHPredicateStore = CreateTempAlloca(
        Builder.getInt1Ty(), CharUnits::One(), "contract.pred.value");
    Builder.CreateStore(Builder.getTrue(), EHPredicateStore);

    assert(Builder.GetInsertBlock());
    EnsureInsertPoint();

    auto *Try = BuildContractCatchAllTry(S.getCond()->getExprLoc(), *this);
    EnterCXXTryStmt(*Try);

    // Try body: evaluate the predicate directly and record its value.
    llvm::Value *CondVal = EmitScalarExpr(S.getCond());
    if (CondVal->getType() != Builder.getInt1Ty())
      CondVal = Builder.CreateIsNotNull(CondVal, "contract.tobool");
    Builder.CreateStore(CondVal, EHPredicateStore);

    // Catch body: report the ExceptionRaised violation while the exception is
    // still live (so the handler can observe it via std::current_exception).
    ExitCXXTryStmtWithCatchIR(*Try, [&] {
      if (isEnforcingContractSemantic(Semantic) ||
          isObservingContractSemantic(Semantic)) {
        // The same data block the predicate-false path builds.
        llvm::Value *DataPtr = emitContractDataBlock(*this, S, ViolationInfo);
        EmitCxaContractViolationCall(S.getContractKind(), Semantic,
                                     ExceptionRaised, DataPtr);
      } else if (Semantic == QuickEnforce) {
        CreateTrap(*this);
      } else {
        llvm_unreachable("Unhandled semantic");
      }
    });

    BranchOn = Builder.CreateLoad(EHPredicateStore);
  } else {
    BranchOn = EmitScalarExpr(S.getCond());
    // In C mode, the condition may be an integer rather than i1.
    // Convert to boolean for the branch.
    if (BranchOn->getType() != Builder.getInt1Ty())
      BranchOn = Builder.CreateIsNotNull(BranchOn, "contract.tobool");
  }

  if (Style == ContractEmissionStyle::Shared && Semantic == Enforce) {
    assert(!getLangOpts().Exceptions &&
           "an enforce check shares its violation block only without "
           "exceptions");
    EnsureInsertPoint();
    ContractData->GetSharedEnforceBlock(*this, S.getContractKind())
        .IncomingPHI->addIncoming(ViolationInfo, Builder.GetInsertBlock());
  }

  // The violation arm is unlikely, as [[unlikely]] would mark it, under every
  // semantic that checks.  The enforce semantics' entry points are noreturn,
  // which already says as much; observe and quick_enforce (whose trap block
  // is shared) had no hint.
  Builder.CreateCondBr(
      BranchOn, End, Violation,
      llvm::MDBuilder(getLLVMContext()).createLikelyBranchWeights());

  // If we're creating a trap, the violation block will be created once for the
  // function. Otherwise, we need to create a call to the violation handler.
  if (Style == ContractEmissionStyle::Inline) {
    EmitBlock(CurContract()->Violation);
    Builder.SetInsertPoint(CurContract()->Violation);

    llvm::Value *DataPtr =
        emitContractDataBlock(*this, S, CurContract()->ViolationInfoGV);

    // For the _pf path, call the predicate_false entry point.
    EmitCxaContractViolationCall(S.getContractKind(), Semantic,
                                 PredicateFailed, DataPtr);

    // For observe semantics, emit an observable checkpoint after the
    // entry point returns, then branch to the end block.
    if (isObservingContractSemantic(Semantic)) {
      // The observe entry point returns. Continue to end.
      Builder.CreateBr(End);
    }
    // For enforce, the entry point is noreturn, so no branch needed.
  }

  EmitBlock(End);

}

void CodeGenFunction::MapContractParameters(const FunctionDecl *FD) {
  const FunctionDecl *Owner = FD->getContractsOwner();
  if (!Owner || Owner == FD)
    return;
  for (const ParmVarDecl *OPD : Owner->parameters()) {
    const ParmVarDecl *PD = FD->getCorrespondingParam(OPD);
    if (PD == OPD || LocalDeclMap.count(OPD))
      continue;
    if (auto It = LocalDeclMap.find(PD); It != LocalDeclMap.end())
      setAddrOfLocalVar(OPD, It->second);
  }
}

/// Refinable bodies: note an evaluation of \p S in the function being
/// emitted.  Unless its semantic is settled, another translation unit's copy
/// of the function may evaluate it differently, so facts about this copy's
/// body may not reach callers that may run another copy (GenerateCode).
void CodeGenFunction::noteContractEvaluation(const ContractStmt &S) {
  CurFnHoldsUnsettledContract = true;
}
