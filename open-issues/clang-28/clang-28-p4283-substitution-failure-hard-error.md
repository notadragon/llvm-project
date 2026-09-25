# CLANG-28: A substitution failure in a P4283 requires-clause is a hard error, not "not satisfied"

**Kind:** defect (rejects-valid)
**Status:** Open -- found 2026-09-25 (review round #12, R12-9)
**Affects:** `-fcontracts-p4283`, a contract whose requires-clause cannot be
substituted for some specialization, or whose conjunction is false before an
operand that cannot be substituted
**Workaround:** guard with a concept that is itself SFINAE-friendly
**GCC:** same defect

## Symptom

[`p4283-substitution-failure-hard-error.cpp`](p4283-substitution-failure-hard-error.cpp)
is rejected: "type 'int' cannot be used prior to '::' because it has no
members", for both `f` and `g`.

## What the wording says

P4283R0 (branch `d4283r0-wording` of `cplusplus_draft`, new paragraph in
[basic.contract]): "If the associated constraints are not satisfied, the
predicate is discarded and no contract assertion is introduced."  That is
ordinary constraint satisfaction: a substitution failure means "not
satisfied" ([temp.constr.atomic]), and a conjunction does not substitute its
second operand when the first is not satisfied ([temp.constr.op]).  The user
confirmed SFINAE applies (2026-09-25).

## Cause

`InstantiateContractSpecifier` (`clang/lib/Sema/SemaContract.cpp`) runs
`SubstExpr` on the clause and then `EvaluateAsBooleanCondition` on the result.
Its return value is ignored, so an unevaluable clause also counts as
satisfied.  Use `CheckConstraintSatisfaction` with the specialization's
arguments, as `CheckFunctionConstraints` does for a function's own
requires-clause.

## Watch test

`clang/test/Contracts/OpenBugs/p4283-substitution-failure.cpp` (XFAIL),
mirrored in the GCC fork.
