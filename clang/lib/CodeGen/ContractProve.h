//===--- ContractProve.h - P4405 proving strategies -------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// Proving strategies for the P4405 prove and diagnose evaluation semantics.
//
// An evaluation with prove or diagnose is diagnosed -- an error for prove, a
// -Wcontract-unproven warning for diagnose -- unless an enabled strategy
// proves its predicate.  The one emission point,
// CodeGenModule::diagnoseUnprovenContract, describes the evaluation in a
// ContractProofQuery and asks proveContract, which asks each enabled strategy
// in the registry (ContractProve.cpp) in turn.  Each strategy lives in a file
// of its own (ContractProveFold.cpp) behind ContractProofStrategy; nothing
// else in code generation knows which strategies exist.
//
// A deferring strategy (one that cannot answer at the emission point, such as
// the proof shadow, ContractProveShadow.cpp, decided by the back end) answers
// Deferred, which proveContract returns when no strategy proved the
// evaluation and a deferring one accepted it.  The emission point then asks
// placeDeferredContractProof to place that strategy's marker, through the
// CodeGenFunction in the query, instead of diagnosing; every later emission
// of the same evaluation (a constructor's other variant, a proof shadow) is
// placed the same way.  A strategy may also take over a diagnostic decided
// at once (takeContractDiagnostic), to issue it in order with the deferred
// ones.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_CLANG_LIB_CODEGEN_CONTRACTPROVE_H
#define LLVM_CLANG_LIB_CODEGEN_CONTRACTPROVE_H

#include "clang/Basic/ContractOptions.h"

namespace clang {
class ASTContext;
class ContractStmt;
class Expr;
class FunctionDecl;
class LangOptions;

namespace CodeGen {
class CodeGenFunction;

/// What a strategy concluded about one evaluation.
enum class ContractProofResult {
  /// Not proven: the evaluation is diagnosed, "cannot be proven".
  Unproven,
  /// Proven, relying on nothing that is not guaranteed to hold.
  Sound,
  /// Proven, but relying on an earlier assertion that is not guaranteed to
  /// hold (one evaluated with ignore, observe or noexcept_observe, or proven
  /// only conditionally).  Only a strategy whose MayDependOnAssumptions is
  /// set may answer this.
  Conditional,
  /// Not proven, and shown to be false whenever it is evaluated: diagnosed
  /// as "contract predicate is always false".  A refinement of Unproven.
  AlwaysFalse,
  /// Not decided here: a deferring strategy will decide, and diagnose, the
  /// evaluation later.  Only a strategy with PlaceDeferred may answer this.
  Deferred,
};

/// Whether \p R suppresses the diagnostic.
inline bool isContractProofProven(ContractProofResult R) {
  return R == ContractProofResult::Sound ||
         R == ContractProofResult::Conditional;
}

/// One evaluation with prove or diagnose, as the emission point sees it.
struct ContractProofQuery {
  ASTContext &Ctx;
  /// The contract assertion.
  const ContractStmt &Contract;
  /// Prove or diagnose.
  ContractEvaluationSemantic Semantic;
  /// The predicate, as the check would evaluate it (instantiated, converted
  /// to bool).  A strategy must never evaluate it at run time or modify it.
  const Expr *Predicate;
  /// The call, for a caller-side evaluation; null for a callee-side one.
  const Expr *CallSite = nullptr;
  /// For a caller-side evaluation of a precondition, the function called,
  /// whose parameters the predicate names: a strategy may use the call's
  /// arguments for them.  Null otherwise.
  const FunctionDecl *Callee = nullptr;
  /// The function being emitted, in which a deferring strategy places its
  /// marker.  Null if there is none.
  CodeGenFunction *CGF = nullptr;
};

/// A proving strategy.  A plain aggregate, so that the registry is
/// constant-initialized.
struct ContractProofStrategy {
  /// For dumps and debugging.
  const char *Name;
  /// Whether a proof may rely on earlier assertions (and so be Conditional).
  bool MayDependOnAssumptions;
  /// Whether the strategy is enabled (its -fcontracts-prove-* flag).
  bool (*IsEnabled)(const LangOptions &LangOpts);
  /// Try to prove \p Q's predicate.
  ContractProofResult (*Prove)(const ContractProofQuery &Q);
  /// For a deferring strategy, else null: place what the strategy emits for
  /// \p Q's evaluation in \p Q.CGF, if the evaluation is deferred to it --
  /// or, with \p Defer, defer it now (after Prove answered Deferred) -- and
  /// return whether it did.
  bool (*PlaceDeferred)(const ContractProofQuery &Q, bool Defer) = nullptr;
  /// Optional: take over the diagnostic of \p Q's evaluation, decided \p R
  /// (Unproven or AlwaysFalse) at once, to issue it later; return whether it
  /// did.
  bool (*TakeDiagnostic)(const ContractProofQuery &Q,
                         ContractProofResult R) = nullptr;
};

/// Ask each enabled strategy about \p Q: the first Sound or AlwaysFalse
/// answer wins, else Conditional if any strategy gave it, else Deferred if a
/// strategy deferred it, else Unproven.  With every strategy disabled,
/// Unproven.
ContractProofResult proveContract(const ContractProofQuery &Q,
                                  const LangOptions &LangOpts);

/// Have the enabled deferring strategy that holds \p Q's evaluation -- or,
/// with \p Defer, the first that accepts it -- place its marker; return
/// whether one did.
bool placeDeferredContractProof(const ContractProofQuery &Q,
                                const LangOptions &LangOpts, bool Defer);

/// Let an enabled strategy take over the diagnostic of \p Q's evaluation,
/// decided \p R at once; return whether one did.
bool takeContractDiagnostic(const ContractProofQuery &Q, ContractProofResult R,
                            const LangOptions &LangOpts);

/// -fcontracts-prove-fold (ContractProveFold.cpp).
extern const ContractProofStrategy ContractProveFoldStrategy;

/// -fcontracts-prove-shadow (ContractProveShadow.cpp).
extern const ContractProofStrategy ContractProveShadowStrategy;

} // namespace CodeGen
} // namespace clang

#endif // LLVM_CLANG_LIB_CODEGEN_CONTRACTPROVE_H
