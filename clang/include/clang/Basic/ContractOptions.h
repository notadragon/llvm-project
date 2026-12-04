//===- ContractOptions.h - C++ Contract Options -----------------*- C++ -*-===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
/// \file
/// Defines common enums and types used by contracts and contract attributes.
//
//===----------------------------------------------------------------------===//

#ifndef LLVM_CLANG_BASIC_CONTRACT_OPTIONS_H
#define LLVM_CLANG_BASIC_CONTRACT_OPTIONS_H

#include "clang/Basic/LLVM.h"
#include "clang/Basic/SourceLocation.h"
#include "llvm/ADT/ArrayRef.h"
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/StringMap.h"
#include "llvm/ADT/StringRef.h"
#include "llvm/Support/ErrorHandling.h"
#include <cassert>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <utility>

namespace llvm {
namespace vfs {
class FileSystem;
} // namespace vfs
} // namespace llvm

namespace clang {
using llvm::StringRef;
class ASTContext;
class DeclContext;
class DiagnosticsEngine;
class SourceManager;

/// The kind of contract, as classified internally by the implementation.
///
/// NOTE: This is deliberately distinct from ContractAssertionKind (the
/// ABI-visible std::contracts::assertion_kind) and is not a renumbering of
/// it: later papers add kinds to each that the other has no counterpart for.
/// Do not cast between them.
enum class ContractKind {
  /// A function precondition
  Pre,

  /// A function post condition
  Post,

  /// contract_assert
  Assert,

};

/// Width of the packed ContractKind field in a serialized ContractStmt.
///
/// The reader and the writer must agree on this, and they are in different
/// files, so neither may spell it as a literal.
inline constexpr unsigned NumContractKindBits = 2;
static_assert(static_cast<unsigned>(ContractKind::Assert) <
                  (1u << NumContractKindBits),
              "NumContractKindBits is too narrow for ContractKind");
/// std::contracts::assertion_kind, as a violation reports it.
enum class ContractAssertionKind {
  Pre = 1,
  Post = 2,
  Assert = 3,
};

/// Contract evaluation mode. Determines whether to check contracts, and
/// whether contract failures cause compile errors.
///
/// Values match std::contracts::evaluation_semantic per
/// [support.contract.enum].  Every enumerator has its value spelled out, and
/// End is one past the last of them: a semantic added later goes immediately
/// above End.
enum class ContractEvaluationSemantic {
  Ignore = 1,
  Observe = 2,
  Enforce = 3,
  QuickEnforce = 4,
  /// Not a semantic: one past the last one.
  End
};

/// The first and last ContractEvaluationSemantic values.
constexpr unsigned FirstContractEvaluationSemantic =
    static_cast<unsigned>(ContractEvaluationSemantic::Ignore);
constexpr unsigned LastContractEvaluationSemantic =
    static_cast<unsigned>(ContractEvaluationSemantic::End) - 1;

/// Not a ContractEvaluationSemantic: what the best fit (clampToAllowed)
/// yields when there is no valid evaluation semantic.
inline constexpr ContractEvaluationSemantic InvalidContractEvaluationSemantic =
    static_cast<ContractEvaluationSemantic>(0);

/// Whether \p V is the value of a ContractEvaluationSemantic.
constexpr bool isContractEvaluationSemanticValue(int64_t V) {
  return V >= FirstContractEvaluationSemantic &&
         V <= LastContractEvaluationSemantic;
}

/// Bitmask (bit N == ContractEvaluationSemantic value N) of the four standard
/// evaluation semantics.  This is the default "all allowed" set for a
/// contract's allowed-semantics mask.  QuickEnforce is deliberately part of
/// it: omitting a semantic from the mask sends a contract that resolves to it
/// down the fallback chain (see clampToAllowed), so the default set must name
/// every standard semantic explicitly.
inline constexpr unsigned AllContractSemanticsMask =
    (1u << static_cast<unsigned>(ContractEvaluationSemantic::Ignore)) |
    (1u << static_cast<unsigned>(ContractEvaluationSemantic::Observe)) |
    (1u << static_cast<unsigned>(ContractEvaluationSemantic::Enforce)) |
    (1u << static_cast<unsigned>(ContractEvaluationSemantic::QuickEnforce));

/// Bitmask of every evaluation semantic there is, whatever the flags make
/// available (gatedContractSemanticsMask): the "no restriction" set a
/// contract's allowed-semantics mask starts from.  Each semantic added after
/// the standard four adds its bit here.
constexpr unsigned allValidContractSemanticsMask() {
  unsigned Mask = AllContractSemanticsMask;
  return Mask;
}
inline constexpr unsigned AllValidContractSemanticsMask =
    allValidContractSemanticsMask();

/// P4451: the semantics a terminating contract assertion may use, the
/// terminating ones: enforce and quick_enforce.
inline constexpr unsigned TerminatingContractSemanticsMask =
    (1u << static_cast<unsigned>(ContractEvaluationSemantic::Enforce)) |
    (1u << static_cast<unsigned>(ContractEvaluationSemantic::QuickEnforce));

/// Width of a ContractStmt's allowed-semantics mask, which it holds in a
/// uint16_t member: bit N for every semantic value N up to
/// LastContractEvaluationSemantic.
inline constexpr unsigned NumContractAllowedMaskBits = 16;
static_assert(AllValidContractSemanticsMask <
                  (1u << NumContractAllowedMaskBits),
              "NumContractAllowedMaskBits is too narrow for the semantics "
              "mask");

class LangOptions;

/// The semantics the flags of \p LangOpts make available: the four standard
/// ones, and each later one whose flag is in effect.  A contract's
/// (flag-independent) allowed set is intersected with this when its
/// semantic is resolved, so a semantic whose flag is off can never be
/// present.
unsigned gatedContractSemanticsMask(const LangOptions &LangOpts);

/// Whether an evaluation with semantic \p S evaluates no predicate at all,
/// at run time or in constant evaluation: ignore, and each later semantic
/// that, like it, checks nothing.
constexpr bool isNonCheckingContractSemantic(ContractEvaluationSemantic S) {
  if (S == ContractEvaluationSemantic::Ignore)
    return true;
  return false;
}

/// Whether an evaluation with semantic \p S checks the predicate and, on a
/// violation, calls the violation handler and then continues: observe, and
/// each later semantic that does the same.
constexpr bool isObservingContractSemantic(ContractEvaluationSemantic S) {
  if (S == ContractEvaluationSemantic::Observe)
    return true;
  return false;
}

/// Whether an evaluation with semantic \p S checks the predicate and, on a
/// violation, calls the violation handler and then terminates: enforce, and
/// each later semantic that does the same.  (quick_enforce calls no
/// handler.)
constexpr bool isEnforcingContractSemantic(ContractEvaluationSemantic S) {
  if (S == ContractEvaluationSemantic::Enforce)
    return true;
  return false;
}

/// Parse a contract evaluation semantic name (e.g. "observe",
/// "quick_enforce") to its enum value.  Returns false if NAME does not name a
/// known semantic.  Single source of truth for semantic-name spelling, shared
/// by every option and configuration that names a semantic.
inline bool contractSemanticFromName(StringRef Name,
                                     ContractEvaluationSemantic &Out) {
  if (Name == "ignore")
    Out = ContractEvaluationSemantic::Ignore;
  else if (Name == "observe")
    Out = ContractEvaluationSemantic::Observe;
  else if (Name == "enforce")
    Out = ContractEvaluationSemantic::Enforce;
  else if (Name == "quick_enforce")
    Out = ContractEvaluationSemantic::QuickEnforce;
  else
    return false;
  return true;
}

/// The canonical spelling for a contract evaluation semantic value; the
/// inverse of contractSemanticFromName.  Returns "invalid" for an
/// out-of-range value.
inline StringRef contractSemanticName(ContractEvaluationSemantic Semantic) {
  switch (Semantic) {
  case ContractEvaluationSemantic::Ignore:
    return "ignore";
  case ContractEvaluationSemantic::Observe:
    return "observe";
  case ContractEvaluationSemantic::Enforce:
    return "enforce";
  case ContractEvaluationSemantic::QuickEnforce:
    return "quick_enforce";
  case ContractEvaluationSemantic::End:
    break;
  }
  return "invalid";
}

// Values match std::contracts::detection_mode per [support.contract.enum].
enum class ContractDetectionMode {
  PredicateFailed = 1,
  ExceptionRaised = 2
};

/// Indicates whether the contract-scope information was pushed before the
/// function's declaration context was available (and so needs special handling
/// when adjusting the context).
enum class ContractScopeOffset { ParentContext, FunctionContext };

/// The contract options for a translation unit: the evaluation semantic
/// -fcontract-evaluation-semantic names, where the resolution of each
/// contract assertion's semantic starts (ContractStmt::resolveSemantic), and
/// what later papers add to it.
class ContractOptions {
public:
  ContractOptions() = default;

  /// The evaluation semantic of the translation unit: set by
  /// -fcontract-evaluation-semantic= (marshalled).  Only a resolver reads
  /// it: an assertion's semantic is resolved from it once and stored.
  ContractEvaluationSemantic DefaultSemantic =
      ContractEvaluationSemantic::Enforce;

};

} // namespace clang

#endif // LLVM_CLANG_BASIC_CONTRACT_OPTIONS_H
