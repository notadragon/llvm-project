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

namespace clang::CodeGen {

enum class ContractEmissionStyle {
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
  std::optional<SharedTrapBlock> TrapBlock;
  std::optional<CurrentContractInfo> CurContract;

  SharedTrapBlock &GetSharedTrapBlock(CodeGenFunction &CGF) {
    if (!TrapBlock)
      TrapBlock = SharedTrapBlock::Create(CGF);
    return *TrapBlock;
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
CodeGenFunction::GetSharedContractViolationTrapBlock(bool Create) {
  if (!ContractData->TrapBlock && !Create)
    return nullptr;
  return ContractData->GetSharedTrapBlock(*this).Block;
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

  // Not yet implemented: observe and enforce need the violation object and a
  // call to the violation handler.
  if (Semantic == Observe || Semantic == Enforce) {
    CGM.ErrorUnsupported(&S, "contract assertion with the observe or enforce "
                             "evaluation semantic");
    return;
  }

  emitCheckForSemantic(S, Semantic);
}

void CodeGenFunction::emitCheckForSemantic(
    const ContractStmt &S, ContractEvaluationSemantic Semantic) {
  // A semantic that checks nothing emits nothing.
  if (isNonCheckingContractSemantic(Semantic)) {
    return;
  }

  const auto Style = [&]() {
    switch (Semantic) {
    case QuickEnforce:
      return ContractEmissionStyle::Shared;
    case Enforce:
    case Observe:
    case ContractEvaluationSemantic::Ignore:
    case ContractEvaluationSemantic::End:
      llvm_unreachable("unhandled semantic");
    }
    llvm_unreachable("unhandled contract evaluation semantic");
  }();

  auto Violation = [&]() {
    switch (Style) {
    case ContractEmissionStyle::Shared:
      assert(Semantic == QuickEnforce);
      return GetSharedContractViolationTrapBlock();
    }
    llvm_unreachable("unhandled contract emission style");
  }();

  llvm::BasicBlock *End = createBasicBlock("contract.end");

  CurrentContractInfo CCInfo{};
  CCInfo.Contract = &S;
  CCInfo.Style = Style;
  CCInfo.Semantic = Semantic;
  CCInfo.Violation = Violation;
  CCInfo.End = End;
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

    // Catch body: a predicate that throws is a violation.
    ExitCXXTryStmtWithCatchIR(*Try, [&] {
      if (Semantic == QuickEnforce) {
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

  // The violation arm is unlikely, as [[unlikely]] would mark it, under every
  // semantic that checks.  The enforce semantics' entry points are noreturn,
  // which already says as much; observe and quick_enforce (whose trap block
  // is shared) had no hint.
  Builder.CreateCondBr(
      BranchOn, End, Violation,
      llvm::MDBuilder(getLLVMContext()).createLikelyBranchWeights());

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
