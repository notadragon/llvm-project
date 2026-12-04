//===--- SemaContract.cpp - Semantic Analysis for Contracts ---------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
//  This file implements semantic analysis for contracts.
//
//===----------------------------------------------------------------------===//

#include "TreeTransform.h"
#include "TypeLocBuilder.h"
#include "clang/AST/ASTConcept.h"
#include "clang/AST/ASTContext.h"
#include "clang/AST/ASTDiagnostic.h"
#include "clang/AST/ASTLambda.h"
#include "clang/AST/CharUnits.h"
#include "clang/AST/EvaluatedExprVisitor.h"
#include "clang/AST/ExprCXX.h"
#include "clang/AST/ExprConcepts.h"
#include "clang/AST/IgnoreExpr.h"
#include "clang/AST/Mangle.h"
#include "clang/AST/RecursiveASTVisitor.h"
#include "clang/AST/StmtCXX.h"
#include "clang/AST/TypeLoc.h"
#include "clang/Basic/ContractOptions.h"
#include "clang/Basic/Module.h"
#include "clang/Lex/Preprocessor.h"
#include "clang/Sema/EnterExpressionEvaluationContext.h"
#include "clang/Sema/Initialization.h"
#include "clang/Sema/Lookup.h"
#include "clang/Sema/Overload.h"
#include "clang/Sema/Ownership.h"
#include "clang/Sema/Scope.h"
#include "clang/Sema/ScopeInfo.h"
#include "clang/Sema/SemaInternal.h"
#include "clang/Sema/SemaProxy.h"
#include "clang/Sema/Template.h"
#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/DenseMap.h"
#include "llvm/ADT/DenseSet.h"
#include "llvm/ADT/STLExtras.h"
#include "llvm/ADT/ScopeExit.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/Support/SaveAndRestore.h"

using namespace clang;
using namespace sema;
using llvm::DenseMap;
using llvm::DenseSet;

class clang::SemaContractHelper {
public:
  static SmallVector<const Attr *>
  buildAttributesWithDummyNode(Sema &S, ParsedAttributes &Attrs,
                               ContractKind CK, SourceLocation Loc,
                               Expr *Cond) {
    // The attributes are checked against a stand-in for the assertion, since
    // the real one is built with them.  The stand-in is a whole statement
    // holding the predicate, so an attribute that looks inside the statement
    // -- [[clang::nomerge]] looks for calls -- sees what the assertion will
    // hold.  An on-stack shell with no storage for its children was walked
    // past its end there.
    Expr *StandIn = Cond ? Cond : S.BuildInvalidContractCondition(Loc, Loc);
    ContractStmt *Dummy = ContractStmt::Create(S.Context, CK, Loc, StandIn);
    // [dcl.attr.likelihood]: the likelihood attributes apply to labels and
    // statements, and this attribute-specifier-seq appertains to the
    // contract assertion, not to a statement (one written before
    // contract_assert does, and does not come here).  So they are ignored
    // with a warning, as an attribute
    // that cannot apply is elsewhere.
    SmallVector<ParsedAttr *, 1> Likelihood;
    for (ParsedAttr &A : Attrs)
      if (A.getKind() == ParsedAttr::AT_Likely ||
          A.getKind() == ParsedAttr::AT_Unlikely)
        Likelihood.push_back(&A);
    for (ParsedAttr *A : Likelihood) {
      S.Diag(A->getLoc(), diag::warn_attribute_ignored) << *A;
      Attrs.remove(A);
    }
    SmallVector<const Attr *> Result;
    S.ProcessStmtAttributes(Dummy, Attrs, Result);
    return Result;
  }
};

ExprResult Sema::ActOnContractAssertCondition(Expr *Cond) {
  assert(currentEvaluationContext().isContractAssertionContext() &&
         "Wrong context for statement");

  // A type-dependent predicate is finished as a full-expression all the same:
  // that is where a generic lambda commits the potential captures the
  // predicate names, and without it they wait for the next full-expression in
  // the body, if there is one, and are otherwise never made -- so an entity
  // the lambda's contract assertions alone name went uncaptured and was
  // reported at instantiation as a reference to a local of the enclosing
  // function, not as a capture for contract assertions only.
  if (Cond->isTypeDependent())
    return ActOnFinishFullExpr(Cond, Cond->getExprLoc(),
                               /*DiscardedValue=*/false);

  ConditionResult Res =
      ActOnCondition(getCurScope(), Cond->getExprLoc(), Cond,
                     Sema::ConditionKind::Boolean, /*MissingOK=*/false);
  if (Res.isInvalid())
    return ExprError();
  Cond = Res.get().second;
  assert(Cond && "a usable condition has an expression");
  return Cond;
}

/// The library's std::contracts::contract_violation, or a null QualType when
/// <contracts> is not in scope.
static QualType getStdContractsTagType(Sema &S, StringRef Name,
                                       SourceLocation Loc) {
  NamespaceDecl *Std = S.getStdNamespace();
  if (!Std)
    return QualType();

  LookupResult NR(S, &S.Context.Idents.get("contracts"), Loc,
                  Sema::LookupNamespaceName);
  if (!S.LookupQualifiedName(NR, Std)) {
    NR.suppressDiagnostics();
    return QualType();
  }
  auto *Contracts = NR.getAsSingle<NamespaceDecl>();
  if (!Contracts)
    return QualType();

  LookupResult CR(S, &S.Context.Idents.get(Name), Loc, Sema::LookupTagName);
  if (!S.LookupQualifiedName(CR, Contracts)) {
    CR.suppressDiagnostics();
    return QualType();
  }
  auto *TD = CR.getAsSingle<TagDecl>();
  if (!TD)
    return QualType();
  return S.Context.getCanonicalTagType(TD);
}

static QualType getContractViolationType(Sema &S, SourceLocation Loc) {
  QualType T = getStdContractsTagType(S, "contract_violation", Loc);
  return !T.isNull() && T->getAsCXXRecordDecl() ? T : QualType();
}

bool Sema::isReplaceableContractViolationHandler(const FunctionDecl *FD) {
  if (!getLangOpts().Contracts || !getLangOpts().CPlusPlus)
    return false;
  if (!FD->getDeclName().isIdentifier() ||
      FD->getName() != "handle_contract_violation")
    return false;
  if (!FD->getDeclContext()->getRedeclContext()->isTranslationUnit())
    return false;
  // [dcl.fct.def.replace] constrains a declaration of the replaceable
  // function, whose parameter-type-list is exactly
  // (const std::contracts::contract_violation&).  A function of that name
  // with any other parameter list is an overload, a different function, and
  // the name is not reserved.
  if (FD->getNumParams() != 1 || FD->isVariadic())
    return false;
  QualType ParmTy = FD->getParamDecl(0)->getType();
  if (!ParmTy->isLValueReferenceType())
    return false;
  // Exactly const: a const volatile reference is another parameter type.
  QualType RefTy = ParmTy->getPointeeType();
  if (RefTy.getQualifiers() != Qualifiers::fromCVRMask(Qualifiers::Const))
    return false;
  QualType ViolationTy = getContractViolationType(*this, FD->getLocation());
  return !ViolationTy.isNull() &&
         Context.hasSameUnqualifiedType(RefTy, ViolationTy);
}

void Sema::CheckContractViolationHandler(FunctionDecl *FD) {
  if (!isReplaceableContractViolationHandler(FD))
    return;

  SourceLocation Loc = FD->getLocation();

  // constexpr and consteval make a function implicitly inline
  // ([dcl.constexpr]), which a replacement function must not be.
  if (FD->isInlineSpecified() || FD->isConstexpr())
    Diag(Loc, diag::err_contract_violation_handler_invalid) << 0;

  if (FD->isExternC())
    Diag(Loc, diag::err_contract_violation_handler_invalid) << 1;

  if (FD->getOwningModule() && FD->getOwningModule()->isNamedModule())
    Diag(Loc, diag::err_contract_violation_handler_invalid) << 2;

  // Its exception specification is free: noexcept and noexcept(false) are
  // both a replacement.
  QualType RetTy = FD->getReturnType();
  if (!RetTy->isVoidType())
    Diag(Loc, diag::err_contract_violation_handler_invalid) << 3;
}

StmtResult Sema::BuildContractStmt(ContractKind CK, SourceLocation KeywordLoc,
                                   Expr *Cond, const ContractStmtParts &Parts) {
  StmtResult Res = ContractStmt::Create(Context, CK, KeywordLoc, Cond, Parts);

  if (auto *CS = Res.getAs<ContractStmt>()) {
    // Whether the predicate can throw decides whether CodeGen guards it for an
    // evaluation_exception violation.  Only Sema can answer that completely
    // (callees' exception specifications, constructors, destructors of
    // temporaries and of deleted objects, default arguments and member
    // initializers, ...), so the answer is computed here and kept on the
    // contract.  A dependent predicate keeps the conservative default; its
    // instantiation comes back through here.
    if (getLangOpts().CXXExceptions && Cond &&
        !Cond->isInstantiationDependent())
      CS->setPredicateCanThrow(canThrow(Cond) != CT_Cannot);

  }

  return Res;
}

StmtResult Sema::ActOnContractAssert(ContractKind CK, SourceLocation KeywordLoc,
                                     Expr *Cond, ContractResultBindingDecl *RND,
                                     ParsedAttributes &ContractAttrs,
                                     ContractStmtParts Parts) {

  // A contract condition is a full-expression and, like any other, must not
  // contain an unexpanded parameter pack.  Diagnose this here on the primary
  // parse; this path is not taken during template instantiation (which goes
  // through TreeTransform::RebuildContractStmt -> BuildContractStmt), where the
  // pack has already been expanded.  Without this an unexpanded pack such as
  // `pre(args[0])` slips through to instantiation and trips an assertion in
  // DiagnoseUnexpandedParameterPack.  Pack expansions and pack indexing leave
  // no unexpanded pack behind, so they are unaffected.
  if (Cond && DiagnoseUnexpandedParameterPack(Cond))
    return StmtError();

  Parts.ResultName = nullptr;
  if (RND) {
    StmtResult NewDeclStmt = ActOnDeclStmt(
        ConvertDeclToDeclGroup(RND), RND->getLocation(), RND->getLocation());

    if (NewDeclStmt.isInvalid())
      return StmtError();
    Parts.ResultName = NewDeclStmt.getAs<DeclStmt>();
  }

  auto BuiltAttrs = SemaContractHelper::buildAttributesWithDummyNode(
      *this, ContractAttrs, CK, KeywordLoc, Cond);
  Parts.Attrs = BuiltAttrs;

  StmtResult Res = BuildContractStmt(CK, KeywordLoc, Cond, Parts);

  if (Res.isInvalid())
    return StmtError();

  if (RND && RND->getType()->isUndeducedAutoType()) {
    return Res;
  }

  // Deliberately NOT ActOnFinishFullStmt: a contract assertion is not an
  // expression-statement, and the generic full-statement finalization would
  // rewrite it into something that is no longer a ContractStmt.  Whenever
  // Cleanup is still dirty, MaybeCreateStmtWithCleanups wraps its argument in
  // CompoundStmt -> StmtExpr -> ExprWithCleanups; every caller then files the
  // result away with ActionResult::getAs<ContractStmt>(), which is a
  // static_cast, so the wrapper lands in the ContractSpecifierDecl as a bogus
  // ContractStmt and the next walk of the contract list reads garbage.
  //
  // The predicate's own cleanups are already an ExprWithCleanups on the
  // condition: ActOnContractAssertCondition finishes it as a full-expression,
  // type-dependent or not.  Anything else left pending must still be
  // discharged rather than merely skipped: the contract's expression
  // evaluation context is potentially-evaluated, so
  // PopExpressionEvaluationContext MERGES its cleanup state into the parent
  // instead of restoring it, and the flag would escape all the way out to
  // ActOnFinishFunctionBody's "Unaccounted cleanups in function" assertion.
  // Discarding them is right, and is the only thing ActOnFinishFullStmt would
  // usefully do here.
  CleanupVarDeclMarking();
  DiscardCleanupsInEvaluationContext();
  return Res;
}

/// Whether \p PVD is a parameter of the function whose contract is being
/// parsed in the contract scope \p S: one declared between \p S and the
/// nearest function boundary.  That boundary is a function prototype scope
/// (a declarator's parameters, also when they are re-entered to late-parse
/// its contracts) or, for a lambda, its body scope, which holds the lambda's
/// parameters and init-captures.
static bool isOwnParameterScope(Scope *S, const ParmVarDecl *PVD) {
  for (Scope *Sc = S ? S->getParent() : nullptr; Sc; Sc = Sc->getParent()) {
    if (Sc->isDeclScope(PVD))
      return true;
    if (Sc->isFunctionPrototypeScope() || (Sc->getFlags() & Scope::BlockScope))
      return false;
  }
  return false;
}

/// ActOnResultNameDeclarator - Called from Parser::ParseFunctionDeclarator()
/// to introduce parameters into function prototype scope.
ContractResultBindingDecl *
Sema::ActOnResultNameDeclarator(ContractKind CK, Scope *S, QualType RetType,
                                SourceLocation IDLoc, IdentifierInfo *II,
                                unsigned FunctionScopeDepth) {
  assert(II && "ResultName requires an identifier");

  bool IsInvalid = false;

  // A result name is only meaningful on a postcondition.  Check that FIRST:
  // it is the fundamental error, and `contract_assert` has no return type at
  // all (the parser supplies no resolver), so RetType is null there and none
  // of the return-type reasoning below could run.  Substitute a placeholder
  // type so we can still build a node and keep parsing the predicate.
  if (CK != ContractKind::Post) {
    Diag(IDLoc, diag::err_contract_result_name_not_allowed) << II;
    IsInvalid = true;
    if (RetType.isNull())
      RetType = Context.IntTy;
  } else if (RetType->isVoidType()) {
    // Adjust the type of the result name to be int so we can actually produce a
    // node.
    RetType = Context.IntTy;
    Diag(IDLoc, diag::err_contract_result_name_void_return) << II;
    IsInvalid = true;
  }

  // If needed, invent a fake placeholder type to represent the result name.
  // This is needed when we encounter a deduced return type on a non-template
  // function. We'll replace this once we've completed the function definition
  // (which must be attached to this declaration).
  bool HasInventedPlaceholderTypes =
      RetType->isUndeducedAutoType() && !RetType->isDependentType();
  if (HasInventedPlaceholderTypes)
    RetType = Context.getAutoType(DeducedKind::DeducedAsDependent, QualType(),
                                  AutoTypeKeyword::Auto);
  auto *New = ContractResultBindingDecl::Create(
      Context, CurContext, IDLoc, II, RetType, HasInventedPlaceholderTypes,
      FunctionScopeDepth);

  if (IsInvalid)
    New->setInvalidDecl();

  // Check for redeclaration of parameters, e.g. int foo(int x, int x);
  //
  // Only on the parser's path (S non-null).  The other callers -- template
  // instantiation and the rebuilds that replace a placeholder result type or
  // move a declaration's contracts onto its definition -- make a copy of a
  // result name that was checked when it was parsed, and have no scope to
  // look anything up in.
  //
  // A name-independent result name (`_`, [basic.scope.scope]) conflicts with
  // nothing: [basic.scope.contract] restricts only a result-name-introducer
  // that is not name-independent.
  if (II && S && !(getLangOpts().CPlusPlus && II->isPlaceholder())) {
    LookupResult R(*this, II, IDLoc, LookupOrdinaryName,
                   RedeclarationKind::ForVisibleRedeclaration);
    LookupName(R, S);
    if (!R.empty()) {
      NamedDecl *PrevDecl = *R.begin();
      if (R.isSingleResult() && PrevDecl->isTemplateParameter()) {
        // Maybe we will complain about the shadowed template parameter.
        DiagnoseTemplateParameterShadow(IDLoc, PrevDecl);
        // Just pretend that we didn't see the previous declaration.
        PrevDecl = nullptr;
      }
      // NOTE: PrevDecl is deliberately cleared above for a shadowed template
      // parameter, so this must tolerate null.
      //
      // [basic.scope.contract]: the conflict is with a parameter of the
      // function this postcondition belongs to.  Lookup from a lambda's
      // contract scope carries on past the lambda into the enclosing
      // function, whose parameters are simply hidden by the result name.
      auto *PVD = dyn_cast_if_present<ParmVarDecl>(PrevDecl);
      if (PVD && !isOwnParameterScope(S, PVD))
        PVD = nullptr;
      if (PVD) {
        Diag(IDLoc, diag::err_contract_result_name_shadows_param) << II;
        Diag(PVD->getLocation(), diag::note_previous_declaration);
        New->setInvalidDecl(true);
      } else if (auto *VD = dyn_cast_if_present<VarDecl>(PrevDecl);
                 VD && VD->isInitCapture()) {
        // [basic.scope.contract]/2: for a lambda, a declaration whose target
        // scope is the nearest enclosing lambda scope -- an init-capture of
        // the lambda whose postcondition this is.  (A simple capture
        // declares nothing.)
        const LambdaScopeInfo *LSI = getCurLambda();
        if (LSI && LSI->CallOperator &&
            VD->getDeclContext() == LSI->CallOperator) {
          Diag(IDLoc, diag::err_contract_result_name_shadows_capture) << II;
          Diag(VD->getLocation(), diag::note_previous_declaration);
          New->setInvalidDecl(true);
        }
      }
      // Anything else it hides draws -Wshadow, as a structured binding's
      // would.
      if (PrevDecl && !New->isInvalidDecl())
        if (NamedDecl *Shadowed = getShadowedDeclaration(New, R))
          CheckShadow(New, Shadowed, R);
    }
  }

  assert((!S || S->isContractAssertScope()) &&
         "a contract scope is a contract-assertion scope");

  // Add the parameter declaration into this scope.  Without a scope nothing
  // would ever remove it from the identifier resolver again, and the copy
  // would go on hiding whatever the name means in the enclosing scope for
  // the rest of the translation unit -- a lambda whose return type is
  // deduced has its result names rebuilt that way once the body is parsed.
  // The copies are found through the rebuild's own declaration map.
  if (S) {
    S->AddDecl(New);
    IdResolver.AddDecl(New);
  }

  return New;
}

using ContractScopeRecord = Sema::ContractScopeRecord;

/// Whether \p FD is the pattern of a member template of a class template
/// specialization that has been explicitly specialized.  The member template
/// the class specialization instantiated is marked too, before the
/// specialization's own declaration is merged with it.
static bool isMemberTemplateSpecialization(const FunctionDecl *FD) {
  const FunctionTemplateDecl *FTD = FD->getDescribedFunctionTemplate();
  return FTD && FTD->isMemberSpecialization();
}

/// Whether \p S is or contains a lambda-expression.
static bool containsLambdaExpr(const Stmt *S) {
  if (!S)
    return false;
  if (isa<LambdaExpr>(S))
    return true;
  return llvm::any_of(S->children(), containsLambdaExpr);
}

/// Whether two locations name the same offset in the same source file, both
/// where they are spelled and where they are expanded.
static bool isSameSourcePosition(const SourceManager &SM, SourceLocation A,
                                 SourceLocation B) {
  if (A.isInvalid() || B.isInvalid())
    return false;
  auto Same = [&](SourceLocation X, SourceLocation Y) {
    FileIDAndOffset DX = SM.getDecomposedLoc(X);
    FileIDAndOffset DY = SM.getDecomposedLoc(Y);
    OptionalFileEntryRef FX = SM.getFileEntryRefForID(DX.first);
    OptionalFileEntryRef FY = SM.getFileEntryRefForID(DY.first);
    return FX && FY && &FX->getFileEntry() == &FY->getFileEntry() &&
           DX.second == DY.second;
  };
  return Same(SM.getExpansionLoc(A), SM.getExpansionLoc(B)) &&
         Same(SM.getSpellingLoc(A), SM.getSpellingLoc(B));
}

/// Whether \p OC and \p NC, contract assertions of declarations of one
/// function at least one of which was read from a module file, are the same
/// tokens of one source file: a textual header declaring the function,
/// included in the global module fragments of two module units, in two header
/// units, or in a module's global module fragment and in a translation unit
/// that imports the module.  Such declarations satisfy the one-definition
/// rule even when a predicate contains a lambda-expression, whose closure
/// types then correspond ([basic.def.odr], [dcl.contract.func]).
static bool isSameAssertionFromModuleFiles(const ASTContext &Ctx,
                                           const FunctionDecl *OrigDecl,
                                           const FunctionDecl *NewDecl,
                                           const ContractStmt *OC,
                                           const ContractStmt *NC) {
  if ((!OrigDecl->isFromASTFile() && !NewDecl->isFromASTFile()) ||
      OrigDecl->getOwningModule() == NewDecl->getOwningModule())
    return false;
  const SourceManager &SM = Ctx.getSourceManager();
  return isSameSourcePosition(SM, OC->getBeginLoc(), NC->getBeginLoc()) &&
         isSameSourcePosition(SM, OC->getEndLoc(), NC->getEndLoc());
}

/// Whether two definitions that name \p VD in corresponding places can
/// satisfy the one-definition rule although each names an object of its own:
/// \p VD is a non-volatile const object with internal or no linkage, of
/// literal type, initialized with a constant expression ([basic.def.odr]).
static bool isConstantExemptFromODR(const ASTContext &Ctx, const VarDecl *VD) {
  QualType T = VD->getType();
  Linkage L = VD->getFormalLinkage();
  return T.isConstQualified() && !T.isVolatileQualified() &&
         T->isLiteralType(Ctx) &&
         (L == Linkage::Internal || L == Linkage::None) &&
         VD->evaluateValue();
}

/// Appends the DeclRefExprs of \p S to \p Refs, in the order in which
/// profiling the statement visits them.
static void collectDeclRefs(const Stmt *S,
                            SmallVectorImpl<const DeclRefExpr *> &Refs) {
  if (!S)
    return;
  if (const auto *DRE = dyn_cast<DeclRefExpr>(S))
    Refs.push_back(DRE);
  for (const Stmt *Child : S->children())
    collectDeclRefs(Child, Refs);
}

/// Whether \p A and \p B, predicates of declarations of one function merged
/// from different module files, are the same under the one-definition rule
/// although they name different objects: a name that refers to a different
/// object in each is not odr-used, and each object is a constant
/// [basic.def.odr] exempts (isConstantExemptFromODR), of the same type and with
/// the same value -- a constant from an unnamed namespace in a header that
/// both module files include.  Any other difference, including any other
/// entity with internal linkage, still makes them differ.
static bool isSamePredicateUpToInternalConstants(ASTContext &Ctx,
                                                 const FunctionDecl *OrigDecl,
                                                 const FunctionDecl *NewDecl,
                                                 const Expr *A,
                                                 const Expr *B) {
  if ((!OrigDecl->isFromASTFile() && !NewDecl->isFromASTFile()) ||
      OrigDecl->getOwningModule() == NewDecl->getOwningModule())
    return false;
  SmallVector<const DeclRefExpr *, 8> RefsA, RefsB;
  collectDeclRefs(A, RefsA);
  collectDeclRefs(B, RefsB);
  if (RefsA.size() != RefsB.size())
    return false;
  SmallVector<std::pair<DeclRefExpr *, ValueDecl *>, 2> Renamed;
  for (auto [RefA, RefB] : llvm::zip_equal(RefsA, RefsB)) {
    const auto *VarA = dyn_cast<VarDecl>(RefA->getDecl());
    const auto *VarB = dyn_cast<VarDecl>(RefB->getDecl());
    // Parameters and other names local to the declaration, and names of one
    // entity, are compared by hasSameExpr.
    if (!VarA || !VarB || VarA->isLocalVarDeclOrParm() ||
        VarB->isLocalVarDeclOrParm() ||
        VarA->getCanonicalDecl() == VarB->getCanonicalDecl())
      continue;
    if (RefA->isNonOdrUse() != NOUR_Constant ||
        RefB->isNonOdrUse() != NOUR_Constant ||
        VarA->getDeclName() != VarB->getDeclName() ||
        !Ctx.hasSameType(VarA->getType(), VarB->getType()) ||
        !isConstantExemptFromODR(Ctx, VarA) ||
        !isConstantExemptFromODR(Ctx, VarB))
      return false;
    llvm::FoldingSetNodeID ValueA, ValueB;
    VarA->evaluateValue()->Profile(ValueA);
    VarB->evaluateValue()->Profile(ValueB);
    if (ValueA != ValueB)
      return false;
    Renamed.push_back({const_cast<DeclRefExpr *>(RefB),
                       const_cast<VarDecl *>(VarA)});
  }
  if (Renamed.empty())
    return false;
  // Compare the predicates with each such name in B naming A's object, then
  // put B back as it was.
  SmallVector<ValueDecl *, 2> Original;
  for (auto [Ref, Var] : Renamed) {
    Original.push_back(Ref->getDecl());
    Ref->setDecl(Var);
  }
  bool Same = Ctx.hasSameExpr(A, B);
  for (auto [Entry, Var] : llvm::zip_equal(Renamed, Original))
    Entry.first->setDecl(Var);
  return Same;
}

void Sema::CheckMergedFunctionContracts(FunctionDecl *FD) {
  // [dcl.contract.func]: a declaration that is not a first declaration has
  // no function-contract-specifier-seq or the same as a first declaration
  // reachable from it; across translation units a diagnostic is required
  // only for declarations attached to a named module.  Declarations from
  // different module files merged into one entity are checked as in one
  // translation unit wherever both have contracts: named modules, header
  // units, global module fragments.  Two from the same module file were
  // checked when it was built.
  if (!getLangOpts().Contracts || FD->isInvalidDecl() ||
      FD->getTemplatedKind() != FunctionDecl::TK_NonTemplate)
    return;
  FunctionDecl *Canon = FD->getCanonicalDecl();
  if (Canon == FD || !FD->hasContracts() || !Canon->hasContracts() ||
      Canon->isInvalidDecl() ||
      FD->getOwningModule() == Canon->getOwningModule())
    return;
  if (CheckEquivalentContractSequence(Canon, FD))
    FD->setInvalidDecl();
}

bool Sema::CheckEquivalentContractSequence(FunctionDecl *OldDecl,
                                           FunctionDecl *NewDecl) {
  // If the new declaration doesn't contain any contracts, that's fine, they can
  // be omitted.
  if (!NewDecl->hasContracts())
    return false;

  // For explicit specializations, we need to find the first declaration of the
  // explicit specialization itself, not the implicit instantiation that may be
  // in the redeclaration chain. The implicit instantiation won't have
  // contracts per [temp.expl.spec]p12.
  FunctionDecl *OrigDecl = nullptr;
  if (NewDecl->getTemplateSpecializationKind() == TSK_ExplicitSpecialization) {
    // If OldDecl is not an explicit specialization, then NewDecl is the first
    // explicit specialization declaration - no previous contracts to compare.
    if (OldDecl->getTemplateSpecializationKind() != TSK_ExplicitSpecialization)
      return false;

    // Compare against the first declaration of the explicit specialization
    // itself: the explicit specialization is a function of its own, and a
    // later declaration of it may not add contracts that its first
    // declaration lacks.  The canonical declaration is the specialization
    // that template argument deduction made, which
    // CheckFunctionTemplateSpecialization marks explicit and moves to the
    // first explicit declaration; that one follows it in the chain.
    FunctionDecl *Canonical = OldDecl->getCanonicalDecl();
    if (OldDecl == Canonical)
      return false;
    for (auto *Redecl : OldDecl->redecls()) {
      if (Redecl->getPreviousDecl() == Canonical) {
        OrigDecl = Redecl;
        break;
      }
    }
    if (!OrigDecl || OrigDecl == NewDecl)
      return false;
  } else if (NewDecl->getDescribedFunctionTemplate() &&
             isMemberTemplateSpecialization(OldDecl)) {
    // An explicit specialization of a member template of a class template
    // specialization -- `template<> template<class Q> void A<int>::f(Q)` --
    // is likewise a function template of its own, but it is not marked by
    // its specialization kind.  Its chain starts with the member template
    // the class specialization instantiated, whose contracts are the primary
    // template's: redeclaring that is the specialization's first
    // declaration, with nothing to compare against, and a later declaration
    // compares with the one that follows it.
    FunctionDecl *Canonical = OldDecl->getCanonicalDecl();
    if (OldDecl == Canonical)
      return false;
    for (auto *Redecl : OldDecl->redecls()) {
      if (Redecl->getPreviousDecl() == Canonical) {
        OrigDecl = Redecl;
        break;
      }
    }
    if (!OrigDecl || OrigDecl == NewDecl)
      return false;
  } else {
    OrigDecl = OldDecl->getCanonicalDecl();
  }

  // A predicate that failed to build leaves the whole sequence invalid, and
  // there is then nothing to compare: the contracts it should hold were never
  // formed.  The error has already been reported, so stop here.
  //
  // This must not be an assertion.  It is reachable with no `this`, no
  // member function and no contract on the other declaration at all --
  //
  //   void f();
  //   void f() pre(nonesuch) { }
  //
  // -- because ParseContractSpecifierSequence stores the sequence on the
  // declarator whether or not the predicate built, so an invalid one reaches
  // declaration merging like any other.
  if (NewDecl->getContracts()->isInvalidDecl()) {
    NewDecl->setInvalidDecl(true);
    return true;
  }
  if (OrigDecl->hasContracts() && OrigDecl->getContracts()->isInvalidDecl()) {
    NewDecl->getContracts()->setInvalidDecl(true);
    NewDecl->setInvalidDecl(true);
    return true;
  }
  ContractSpecifierDecl *OrigContractSpec = OrigDecl->getContracts();
  ContractSpecifierDecl *NewContractSpec = NewDecl->getContracts();
  ArrayRef<const ContractStmt *> OrigContracts, NewContracts;
  if (OrigContractSpec)
    OrigContracts = OrigContractSpec->contracts();

  NewContracts = NewContractSpec->contracts();

  enum DifferenceKind {
    DK_None = -1,
    DK_OrigMissing,
    DK_NumContracts,
    DK_Kind,
    DK_ResultName,
    DK_Cond,
  };
  unsigned ContractIndex = 0;

  // [dcl.contract.func] (P2900)
  // A declaration E of a function f that is not a first declaration shall have
  // either no function contract-specifier-seq or the same
  // function-contract-specifier-seq as any first declaration D reachable from
  // E.
  const DifferenceKind DK = [&] {
    // Contracts may be omitted from following declarations.
    if (NewContracts.empty())
      return DK_None;

    // ... But if they exist, they must be present on the original declaration.
    if (OrigContracts.empty())
      return DK_OrigMissing;

    if (OrigContracts.size() != NewContracts.size())
      return DK_NumContracts;

    // ... And if they exist on the original declaration, they must be the same.
    for (; ContractIndex < OrigContracts.size(); ++ContractIndex) {
      auto *OC = OrigContracts[ContractIndex];
      auto *NC = NewContracts[ContractIndex];

      if (OC->getContractKind() != NC->getContractKind())
        return DK_Kind;
      if (OC->hasResultName() != NC->hasResultName())
        return DK_ResultName;
      // Each lambda-expression has a closure type of its own, so a predicate
      // containing one that is written again is never the same
      // ([dcl.contract.func]).  In one translation unit the closure types
      // already differ; declarations merged from different module files may
      // share them, and are rejected all the same wherever both are visible.
      // But the same tokens of one header, one of them read from a module
      // file, are one predicate under the ODR, not a lambda written again.
      bool HasLambda = containsLambdaExpr(OC->getCond()) ||
                       containsLambdaExpr(NC->getCond());
      if (HasLambda && OC != NC &&
          !isSameAssertionFromModuleFiles(Context, OrigDecl, NewDecl, OC, NC))
        return DK_Cond;
      if (!HasLambda && !Context.hasSameExpr(OC->getCond(), NC->getCond()) &&
          !isSamePredicateUpToInternalConstants(Context, OrigDecl, NewDecl,
                                                OC->getCond(), NC->getCond()))
        return DK_Cond;
    }
    return DK_None;
  }();

  // Nothing to diagnose.
  if (DK == DK_None)
    return false;

  NewContractSpec->setInvalidDecl(true);

  assert(!NewContracts.empty() && "Cannot diagnose empty contract sequence");
  SourceRange NewContractRange = SourceRange(
      NewContracts.front()->getBeginLoc(), NewContracts.back()->getEndLoc());
  SourceRange OrigContractRange =
      OrigContracts.empty()
          ? SourceRange(OrigDecl->getEndLoc(), OrigDecl->getEndLoc())
          : SourceRange(OrigContracts.front()->getBeginLoc(),
                        OrigContracts.back()->getEndLoc());

  // Otherwise, we're producing a diagnostic.
  // A friend redeclaring a member of another class is not its out-of-line
  // definition.
  Diag(NewDecl->getLocation(), diag::err_function_different_contract_seq)
      << (isa<CXXMethodDecl>(NewDecl) && !NewDecl->getFriendObjectKind())
      << NewContractRange;

  if (DK == DK_NumContracts || DK == DK_OrigMissing) {
    int PluralSelect =
        OrigContracts.empty() + (OrigContracts.size() < NewContracts.size());
    Diag(OrigDecl->getLocation(), diag::note_contract_spec_seq_arity_mismatch)
        << PluralSelect << OrigContracts.size() << NewContracts.size()
        << OrigContractRange;
    return true;
  }

  auto *OC = OrigContracts[ContractIndex];
  auto *NC = NewContracts[ContractIndex];

  // The part of each assertion that differs, which both notes mark.
  auto GetRangeForNote = [&](const ContractStmt *CS) -> SourceRange {
    switch (DK) {
    case DK_Kind:
      return SourceRange(CS->getBeginLoc(), CS->getBeginLoc());
    case DK_ResultName:
      return CS->hasResultName() ? CS->getResultName()->getSourceRange()
                                 : CS->getCond()->getSourceRange();
    case DK_Cond:
      return CS->getCond()->getSourceRange();
    case DK_OrigMissing:
    case DK_NumContracts:
    case DK_None:
      break;
    }
    llvm_unreachable("unhandled enum value");
  };

  Diag(NC->getBeginLoc(), diag::note_mismatched_contract)
      << GetRangeForNote(NC);

  // The note saying what the earlier declaration had: one per kind of
  // difference, each part of an assertion naming its own.
  switch (DK) {
  case DK_Kind:
  case DK_ResultName:
  case DK_Cond:
    // The note's %select starts at DK_Kind: the kinds before it are diagnosed
    // above without one.
    Diag(OC->getBeginLoc(), diag::note_previous_contracts)
        << (DK - DK_Kind) << (int)OC->getContractKind() << OC->hasResultName()
        << GetRangeForNote(OC);
    break;
  case DK_OrigMissing:
  case DK_NumContracts:
  case DK_None:
    llvm_unreachable("diagnosed above");
  }

  return true;
}

void Sema::DiagnoseContractOnDeletedOrDefaulted(FunctionDecl *FD) {
  if (!FD->hasContracts())
    return;
  bool Deleted = FD->isDeletedAsWritten();
  if (!Deleted && !(FD->isExplicitlyDefaulted() && FD->isFirstDecl()))
    return;
  Diag(FD->getLocation(), diag::err_contract_on_deleted_or_defaulted)
      << !Deleted << FD;
}

/// [dcl.contract.func]: a virtual function shall not have a
/// function-contract-specifier-seq.  True if \p FD is one, which is then
/// diagnosed -- once, where a member of a class template is virtual already
/// in its pattern.
static bool diagnoseContractOnVirtualFunction(Sema &S, FunctionDecl *FD,
                                              bool IsInstantiation) {
  const auto *MD = dyn_cast<CXXMethodDecl>(FD);
  if (!MD || !MD->isVirtual())
    return false;
  const auto *Pattern = dyn_cast_if_present<CXXMethodDecl>(
      IsInstantiation ? FD->getTemplateInstantiationPattern() : nullptr);
  if (Pattern && Pattern->isVirtual())
    return true;
  S.Diag(FD->getLocation(), diag::err_contract_on_virtual_function) << FD;
  return true;
}

void Sema::CheckFunctionContracts(FunctionDecl *FD, bool IsDefinition,
                                  bool IsInstantiation) {
  assert(FD && FD->hasContracts() &&
         "only functions with contracts are checked");

  DiagnoseContractOnDeletedOrDefaulted(FD);
  if (diagnoseContractOnVirtualFunction(*this, FD, IsInstantiation))
    return;

  // [temp.deduct.guide]: a deduction guide is not a function, and its
  // grammar has no function-contract-specifier-seq.
  if (isa<CXXDeductionGuideDecl>(FD)) {
    Diag(FD->getContracts()->getLocation(),
         diag::err_contract_on_deduction_guide);
    return;
  }

}

/// ActOnFinishContractSpecifierSequence - This is called after a
/// contract-specifier-seq has been parsed.
ContractSpecifierDecl *
Sema::ActOnFinishContractSpecifierSequence(ArrayRef<ContractStmt *> Contracts,
                                           SourceLocation Loc) {
  assert(!Contracts.empty() && "Expected at least one contract");

  return ContractSpecifierDecl::Create(Context, CurContext, Loc, Contracts);
}

Expr *Sema::BuildInvalidContractCondition(SourceLocation Begin,
                                          SourceLocation End) {
  // ContractStmt requires a condition, and CreateRecoveryExpr makes none
  // under -fno-recovery-ast.
  ExprResult Recovery = CreateRecoveryExpr(Begin, End, {}, Context.BoolTy);
  if (Recovery.isUsable())
    return Recovery.get();
  return CXXBoolLiteralExpr::Create(Context, true, Context.BoolTy, Begin);
}

ContractStmt *Sema::BuildInvalidContractStmt(ContractKind CK,
                                             SourceLocation KeywordLoc) {
  Expr *Cond = BuildInvalidContractCondition(KeywordLoc, KeywordLoc);
  ContractStmt *CS = ContractStmt::Create(Context, CK, KeywordLoc, Cond);
  CS->setInvalid();
  return CS;
}

void Sema::ActOnLateParsedFunctionContracts(FunctionDecl *FD,
                                            bool IsDefinition) {
  FunctionDecl *Prev = FD->getPreviousDecl();
  // As MergeFunctionDecl does for contracts parsed with the declarator, a
  // redeclaration whose contracts differ is invalid and goes no further.
  if (Prev && !FD->isInvalidDecl() &&
      CheckEquivalentContractSequence(Prev, FD)) {
    FD->setInvalidDecl();
    return;
  }
  ActOnContractsOnFinishFunctionDecl(FD, IsDefinition);
}

/// A definition that omits its function's contracts does not name its own
/// parameters in them, but the contracts read those parameters whenever it is
/// called, so a parameter they name is used (no -Wunused-parameter).
static void markParamsNamedInContractsReferenced(const FunctionDecl *Owner,
                                                 const FunctionDecl *FD) {
  struct Finder : RecursiveASTVisitor<Finder> {
    const FunctionDecl *Owner, *FD;
    Finder(const FunctionDecl *Owner, const FunctionDecl *FD)
        : Owner(Owner), FD(FD) {}
    bool VisitDeclRefExpr(DeclRefExpr *E) {
      if (auto *PVD = dyn_cast<ParmVarDecl>(E->getDecl());
          PVD && PVD->getDeclContext() == Owner)
        const_cast<ParmVarDecl *>(FD->getCorrespondingParam(PVD))
            ->setReferenced();
      return true;
    }
  } F(Owner, FD);
  F.TraverseDecl(Owner->getContracts());
}

void Sema::ActOnContractsOnFinishFunctionDecl(FunctionDecl *D,
                                              bool IsDefinition) {
  // Checked with the contracts, once the parser attaches them.
  if (FunctionContractsPending)
    return;

  FunctionDecl *FD;
  if (FunctionTemplateDecl *FunTmpl = dyn_cast<FunctionTemplateDecl>(D))
    FD = FunTmpl->getTemplatedDecl();
  else
    FD = D;

  // [temp.expl.spec]p12
  // ... and function-contract-specifier appearing in the declaration of a
  // template have no effect on an explicit specialization of
  // that template.
  //
  // An explicit specialization inherits from an earlier declaration of that
  // same specialization that has contracts -- not from the declaration an
  // implicit instantiation of the enclosing class template made for the
  // member, which carries the template's.  (The specialization kind cannot
  // tell them apart: it is shared by the whole redeclaration chain.)
  FunctionDecl *First = FD->getFirstDecl();
  // An explicit specialization of a member template of a class template
  // specialization is not marked by its specialization kind, but its chain
  // starts the same way, with the member template the class specialization
  // instantiated (which is marked a member specialization); that
  // declaration's contracts are the primary template's, not its own.
  if (FD->getTemplateSpecializationKind() == TSK_ExplicitSpecialization ||
      (FD->getDescribedFunctionTemplate() && First != FD &&
       isMemberTemplateSpecialization(First))) {
    First = FD;
    for (FunctionDecl *P = FD->getPreviousDecl(); P; P = P->getPreviousDecl()) {
      auto *Cls =
          dyn_cast<ClassTemplateSpecializationDecl>(P->getLexicalDeclContext());
      if (Cls && Cls->getSpecializationKind() == TSK_ImplicitInstantiation)
        continue;
      if (P->hasContracts()) {
        First = P;
        break;
      }
    }
  }

  // If the new declaration/definition doesn't have contracts, and its previous
  // declarations didn't have contracts or it's a specialization which doesn't
  // inherit the contracts, then there's nothing to do.

  if (!FD->hasContracts() && !First->hasContracts()) {
    return;
  }

  // A naked function has no prologue or epilogue in which a contract
  // assertion could be evaluated, and its parameters cannot be named
  // outside inline assembly.  Checked here, where the
  // declaration's attributes are known, for the declaration introducing the
  // contracts and for any later one that adds the attribute.
  if (const auto *NA = FD->getAttr<NakedAttr>()) {
    Diag(NA->getLocation(), diag::err_contract_on_naked_function) << FD;
    return;
  }

  // A definition that omits the contracts of the declaration introducing them
  // gets no copy of its own: they stay with that declaration, whose
  // parameters constant evaluation and code generation map to the
  // definition's (FunctionDecl::getContractsInEffect).  An instantiation gets
  // its own, substituted from the pattern that owns them.  The definition's
  // parameters are still subject to the rules the contracts impose on every
  // declaration, and are used by them.
  if (First->hasContracts() && !FD->hasContracts()) {
    assert(First->getContracts() == FD->getContractsInEffect() &&
           "the contracts in effect are those of the introducing declaration");
    if (IsDefinition && !FD->isTemplateInstantiation() &&
        !FD->isInvalidDecl()) {
      markParamsNamedInContractsReferenced(First, FD);
    }
    return;
  }

  if (!FD->hasContracts())
    return;

  assert(FD->hasContracts() && "only functions with contracts are checked");

  ContractSpecifierDecl *CSD = FD->getContracts();

  if (!D->isTemplateInstantiation()) {
    // Note: IsInstantiation here means whether we're calling during the
    // instantiation of the contract specifier, rather than whether the FD
    // declares a function instantiation.
    CheckFunctionContracts(FD, IsDefinition, /*IsInstantiation=*/false);
  }

  // When the declared return type of a non-templated function contains a
  // placeholder type, a postcondition-specifier with a result-name-introducer
  // shall be present only on a definition.
  if (CSD->hasInventedPlaceholderTypes() && !FD->isTemplateInstantiation() &&
      !FD->isTemplated()) {
    if (!IsDefinition && !FD->isThisDeclarationADefinition()) {
      Diag(CSD->getCanonicalResultName()->getLocation(),
           diag::err_contract_result_name_deduced_non_definition)
          << CSD->getCanonicalResultName();
      Diag(FD->getReturnTypeSourceRange().getBegin(),
           diag::note_contract_function_return_type)
          << FD->getReturnTypeSourceRange();
      for (auto *RND : CSD->result_names())
        RND->setInvalidDecl(true);
    }
  }
}

static const DeclContext *
walkUpDeclContextToFunction(const DeclContext *DC, bool AllowLambda = false) {
  while (true) {
    assert(DC &&
           "the walk ends at a function before leaving the translation unit");
    if (isa<BlockDecl>(DC) || isa<EnumDecl>(DC) || isa<CapturedDecl>(DC) ||
        isa<RequiresExprBodyDecl>(DC) || isa<LinkageSpecDecl>(DC) ||
        (isa<CXXRecordDecl>(DC) && cast<CXXRecordDecl>(DC)->isLambda())) {
      DC = DC->getParent();
    } else if (!AllowLambda && isa<CXXMethodDecl>(DC) &&
               cast<CXXMethodDecl>(DC)->getOverloadedOperator() == OO_Call &&
               cast<CXXRecordDecl>(DC->getParent())->isLambda()) {
      DC = DC->getParent()->getParent();
    } else
      break;
  }
  if (DC) {
    if (!DC->isFunctionOrMethod()) {
      assert((!DC->getParent() || !DC->getParent()->isFunctionOrMethod()) &&
             "a non-function context is outside every function");
      assert(!DC->getLexicalParent() ||
             !DC->getLexicalParent()->isFunctionOrMethod());
    }
  }
  if (DC && !DC->isFunctionOrMethod())
    return nullptr;
  return DC;
}

ArrayRef<Sema::ContractScopeRecord> Sema::getContractScopes() const {
  return llvm::ArrayRef(ContractScopeStack.begin(), ContractScopeStack.end());
}

const DeclContext *
Sema::ContractScopeRecord::getFunctionContext(bool AllowLambda) const {
  if (!ContextAtPush->isFunctionOrMethod() ||
      (isLambdaCallOperator(ContextAtPush) && !AllowLambda))
    return walkUpDeclContextToFunction(ContextAtPush, AllowLambda);
  return ContextAtPush;
}

const Sema::ContractScopeRecord *Sema::getCurrentContractEntry() const {
  auto EntryList = getContractScopes();
  if (EntryList.empty())
    return nullptr;
  return &EntryList.back();
}

Sema::ContractScopeRAII::ContractScopeRAII(Sema &S, ContractKind CK,
                                           ContractScopeOffset ScopeOffset,
                                           SourceLocation Loc)
    : S(S) {
  S.PushContractScope(CK, ScopeOffset, Loc);
}

Sema::ContractScopeRAII::~ContractScopeRAII() { S.PopContractScope(); }

void Sema::PushContractScope(ContractKind Kind, ContractScopeOffset ScopeOffset,
                             SourceLocation Loc) {
  ContractScopeRecord Record{};
  Record.Index = static_cast<unsigned>(ContractScopeStack.size());
  Record.Kind = Kind;
  Record.ScopeOffset = ScopeOffset;
  Record.KeywordLoc = Loc;
  Record.ContextAtPush = CurContext;
  Record.PreviousCXXThisType = CXXThisTypeOverride;
  Record.FunctionIndex = static_cast<unsigned>(
      FunctionScopes.empty() ? 0ul : FunctionScopes.size() - 1);
  Record.FunctionScopeAtPush = getCurFunction();
  Record.AddedConstToCXXThis = false;
  Record.WasInContractContext = ExprEvalContexts.back().InContractAssertion;

  // Setup the constification context when building declref expressions.
  ExprEvalContexts.back().InContractAssertion = true;
  assert(CurContext && "a contract is parsed in a context");

  if (auto Pos = ContractScopeIndexMap.find(CurContext);
      Pos != ContractScopeIndexMap.end())
    Record.PrevIndexForContext = Pos->second;
  ContractScopeIndexMap[CurContext] = Record.Index;
  // P2900R8 [expr.prim.this]p2
  //   If the expression 'this' appears ... in a contract assertion
  //     (including as the result of the implicit transformation in the body of
  //     a non-static member function and including in the bodies of nested
  //     lambda-expressions),
  // ...
  //  const is combined with the cv-qualifier-seq used to generate the resulting
  //  type (see below
  if (!CXXThisTypeOverride.isNull()) {
    assert(CXXThisTypeOverride->isPointerType() && "'this' has pointer type");
    QualType ClassType = CXXThisTypeOverride->getPointeeType();
    if (!ClassType.isConstQualified()) {
      // In the predicate `*this` is const: add the qualifier (popping the
      // scope restores PreviousCXXThisType), and record that the contract
      // added it, for the diagnostic when that const rejects a member call.
      ClassType.addConst();
      Record.AddedConstToCXXThis = true;
      CXXThisTypeOverride = Context.getPointerType(ClassType);
    }
  }

  if (Record.FunctionScopeAtPush) {
    auto *LastScope = Record.FunctionScopeAtPush;
    Record.PrevFunctionScopeContractIndex = LastScope->ContractScopeIndex;
    LastScope->ContractScopeIndex = Record.Index;
  }

  ContractScopeStack.push_back(Record);
}

ContractScopeRecord Sema::PopContractScope() {
  assert(!ContractScopeStack.empty() &&
         "a contract scope is popped only after it was pushed");

  auto Record = ContractScopeStack.back();
  ContractScopeStack.pop_back();

  assert(ContractScopeIndexMap.contains(Record.ContextAtPush) &&
         ContractScopeIndexMap[Record.ContextAtPush] == Record.Index);
  if (Record.PrevIndexForContext != unsigned(-1))
    ContractScopeIndexMap[Record.ContextAtPush] = Record.PrevIndexForContext;
  else
    ContractScopeIndexMap.erase(Record.ContextAtPush);

  assert(ExprEvalContexts.back().InContractAssertion == true &&
         "a contract scope is popped in its own evaluation context");
  ExprEvalContexts.back().InContractAssertion = Record.WasInContractContext;
  CXXThisTypeOverride = Record.PreviousCXXThisType;

  if (Record.FunctionScopeAtPush) {

    if (FunctionScopes.back() == Record.FunctionScopeAtPush) {
      assert(FunctionScopes.back()->ContractScopeIndex != unsigned(-1) &&
             "the function scope records the contract scope it pushed");
      FunctionScopes.back()->ContractScopeIndex =
          Record.PrevFunctionScopeContractIndex;
    } else {
      assert(getFunctionScopes().empty() ||
             FunctionScopes.size() < Record.FunctionIndex);
    }
  }

  return Record;
}

const ContractScopeRecord *
Sema::getFirstEnclosingContractScopeForContext(const DeclContext *DC) const {
  for (unsigned I = 0; I < ContractScopeStack.size(); ++I) {
    if (ContractScopeStack[I].ContextAtPush->Encloses(DC)) {
      return &ContractScopeStack[I];
    }
  }
  return nullptr;
}

const ContractScopeRecord *
Sema::getLastEnclosingContractScopeForContext(const DeclContext *DC) const {
  unsigned LastEnclosingIdx = unsigned(-1);
  for (unsigned I = 0; I < ContractScopeStack.size(); ++I) {
    if (ContractScopeStack[I].ContextAtPush->Encloses(DC)) {
      LastEnclosingIdx = I;
    }
  }
  if (LastEnclosingIdx == unsigned(-1))
    return nullptr;
  assert(ContractScopeStack.size() > LastEnclosingIdx &&
         "the enclosing contract scope is on the stack");
  return &ContractScopeStack[LastEnclosingIdx];
}

const ContractScopeRecord *
Sema::getFirstEnclosedContractScopeForContext(const DeclContext *DC) const {
  for (unsigned I = 0; I < ContractScopeStack.size(); ++I) {
    if (DC->Encloses(ContractScopeStack[I].ContextAtPush) ||
        DC->Equals(ContractScopeStack[I].ContextAtPush))
      return &ContractScopeStack[I];
  }
  return nullptr;
}

