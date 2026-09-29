# CLANG-607: `[[clang::contract_semantic]]` has no effect

**Kind:** defect (wrong code: the attribute is silently ignored)
**Status:** Open, ready to fix (DECISIONS.md M6, answered 2026-09-29: b --
remove `[[clang::contract_semantic]]` entirely, and `contract_message`'s unread
`IncludeSourceText` argument) -- found 2026-09-28 (batch 82, while fixing
CLANG-508)
**Affects:** `-fcontracts`; every use of `[[clang::contract_semantic("...")]]`
on a contract assertion, with or without its condition argument
**Workaround:** select the semantic through the configuration file or the
command line instead
**GCC:** not applicable (GCC has no such attribute)

## Symptom

[`contract-semantic-attr-no-effect.cpp`](contract-semantic-attr-no-effect.cpp),
`-fcontract-evaluation-semantic=observe`: `pre [[clang::contract_semantic("ignore")]] (x > 0)`
still reports the violation.  The same holds with `("ignore", true)`, in a
template and out of one.

## Cause

`handleContractSemanticAttr` (`clang/lib/Sema/SemaStmtAttr.cpp`) builds a
`ContractSemanticAttr`, but nothing reads it: the semantic is resolved from
the configuration alone (`ContractStmt::getSemantic` / `ensureRuntimeSemantic`
in `clang/lib/AST/StmtCXX.cpp`, `ContractOptions::resolveContractSemantic`).
`[[clang::contract_message]]`, its sibling, is consumed for the message, but
its `IncludeSourceText` condition is not read either.

Fix direction: decide what the attribute means relative to the configuration
(the `Override` argument suggests: overrides it when true, a default otherwise)
and feed it into the resolution, or remove the attribute.

## Watch test

`clang/test/Contracts/OpenBugs/contract-semantic-attr-no-effect.cpp` (XFAIL).
No GCC mirror.

## Fix (per M6 = b)

Remove the `ContractSemantic` attribute (`Attr.td`, its handler in
`SemaStmtAttr.cpp`, `TemplateInstantiator::TransformContractSemanticAttr`,
serialization, and `ContractSemanticDocs` in `AttrDocs.td`) and
`ContractMessage`'s `IncludeSourceText`/`DependentCondition` arguments (and
the sentence about them in `ContractMessageDocs`).  Tests that use
`contract_semantic` change or go; the watch test above goes with the fix.
