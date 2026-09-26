# CLANG-544: Contracts added or changed on an out-of-line destructor redeclaration are accepted

**Kind:** defect (accepts-invalid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-a-12)
**Affects:** an out-of-line destructor definition (defaulted or with a body)
whose contract-specifier-sequence differs from the first declaration's
**Workaround:** none needed for valid code
**GCC:** diagnoses the non-defaulted forms; crashes on the defaulted form,
and on an out-of-line `= default` that validly repeats the contracts

## Symptom

[`dtor-redecl-contracts-not-compared.cpp`](dtor-redecl-contracts-not-compared.cpp):

- `-DTC=1` (constructor, `S::S () pre (true) = default;` adding a contract):
  "method out-of-line definition differs in contract specifier sequence".
- `-DTC=2` (the same for a destructor), `-DTC=3` (destructor with a body,
  adding `pre (true)`) and `-DTC=4` (`pre (true)` in class, `pre (false)`
  out of line): accepted with no diagnostic.

## Cause

Not located precisely.  `Sema::CheckEquivalentContractSequence`
(`clang/lib/Sema/SemaContract.cpp`), called from `Sema::MergeFunctionDecl`
and `Sema::MergeCXXFunctionDecl`, diagnoses the constructor form, so the
destructor's redeclaration either never reaches it or reaches it before its
contracts are attached (the function returns early when
`!NewDecl->hasContracts()`).  Destructor declarators are built through
`CheckDestructorDeclarator`, a separate path from constructors; start there.

## Watch test

`clang/test/Contracts/OpenBugs/dtor-redecl-contracts-not-compared.cpp`
(XFAIL).  GCC mirror (expected pass, the forms with a body):
`gcc/testsuite/g++.dg/contracts/cpp26/open-bug-dtor-redecl-contracts-not-compared.C`.
