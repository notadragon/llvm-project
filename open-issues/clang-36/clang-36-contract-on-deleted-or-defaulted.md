# CLANG-36: A contract on a deleted function, or on one defaulted on its first declaration, is accepted

**Kind:** defect (accepts-invalid)
**Status:** Open -- found 2026-09-25 (review round #12, C-bugtrail#60)
**Affects:** `-fcontracts`; a function-contract-specifier on `= delete`, or on
`= default` written on the first declaration
**Workaround:** none needed for valid code; do not write such a contract
**GCC:** diagnoses both ("deleted function ... cannot have a
function-contract-specifier", "... defaulted on its first declaration cannot
have a function-contract-specifier")

## Symptom

[`contract-on-deleted-or-defaulted.cpp`](contract-on-deleted-or-defaulted.cpp)
compiles with no diagnostic (exit 0).  The contract is dropped on the floor:
neither function has a body for it to guard.

## Cause

[dcl.contract.func] makes both declarations ill-formed (its third case, a
virtual function, is lifted by P3097, which the branch implements).  Nothing
in Clang checks it: `Sema::SetDeclDeleted` and `Sema::SetDeclDefaulted`
(`clang/lib/Sema/SemaDeclCXX.cpp`) never look at the declaration's
`ContractSpecifierDecl`, and `DiagnosticSemaKinds.td` has no such diagnostic.
GCC's check is `check_contract_on_defaulted_or_deleted`
(`gcc/cp/contracts.cc`), which also drops the contract after diagnosing it.

## Watch test

`clang/test/Contracts/OpenBugs/contract-on-deleted-or-defaulted.cpp` (XFAIL),
mirrored in the GCC fork as an expected pass.
