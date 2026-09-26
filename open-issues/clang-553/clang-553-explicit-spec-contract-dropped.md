# CLANG-553: An explicit specialization declared with a contract and defined without one loses the contract

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-c-13)
**Affects:** `-fcontracts`; an explicit specialization of a function
template whose first declaration has function-contract-specifiers and whose
definition omits them
**Workaround:** repeat the contract on the specialization's definition
**GCC:** drops it too, and stock GCC as well (GCC-552 in that fork); GCC
additionally fails to diagnose mismatched contracts between the two
declarations, which Clang does diagnose

## Symptom

[`explicit-spec-contract-dropped.cpp`](explicit-spec-contract-dropped.cpp),
with `-fcontract-evaluation-semantic=observe`: prints only `after`; the
x > 5 precondition of `ft<int>` is never checked.  A specialization whose
definition repeats the contract is checked.

## Cause

`Sema::ActOnContractsOnFinishFunctionDecl` (`clang/lib/Sema/SemaContract.cpp`)
rebuilds the first declaration's contracts onto a definition that omits
them only when `!IsTemplateSpecialization`.  That exclusion implements
[temp.expl.spec]/12 (the primary template's contracts do not apply to an
explicit specialization), but `First` here is `FD->getFirstDecl ()`, the
specialization's own first declaration, whose contracts do apply.  Fix
direction: exclude only contracts that come from the primary template, and
inherit from the specialization's own first declaration.

## Watch test

`clang/test/Contracts/OpenBugs/explicit-spec-contract-dropped.cpp` (XFAIL),
plus the expected pass `explicit-spec-contract-mismatch.cpp` pinning the
mismatch diagnostic GCC lacks; mirrored in the GCC fork
(`g++.dg/contracts/cpp26/open-bug-explicit-spec-contract-dropped.C`,
`open-bug-explicit-spec-contract-mismatch.C`).
