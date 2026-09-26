# CLANG-502: A constructor-precondition / destructor-postcondition call that selects a static overload is rejected

**Kind:** defect (rejects valid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-3)
**Affects:** `-fcontracts`; an unqualified call in a constructor's
precondition or a destructor's postcondition whose overload set mixes static
and non-static member functions and resolves to a static one
**Workaround:** qualify the call (`S::mixed(1.0)`)
**GCC:** has the same defect, also on stock GCC (GCC-502 in that fork's
bug-reports/)

## Symptom

[`ctor-pre-static-overload.cpp`](ctor-pre-static-overload.cpp):

```
error: cannot access non-static member 'mixed' in the precondition of a
       constructor because no object is within its lifetime there
error: cannot access non-static member 'mixed' in the postcondition of a
       destructor because no object is within its lifetime there
```

[over.call.func]/3 makes the call ill-formed only "if overload resolution
selects a non-static member function"; here `static bool mixed(double)` is
selected.

## Cause

`Sema::BuildImplicitMemberExpr` (`clang/lib/Sema/SemaExprMember.cpp`) issues
`err_contract_member_access_without_object` for any implicit member reference
in a constructor precondition or destructor postcondition, before the call's
overload resolution; for an overload set it cannot know yet which function is
selected.

Fix direction: for an overload set, build the implicit member expression and
diagnose once the call has resolved to a non-static member function
(`BuildCallToMemberFunction`), keeping the early diagnostic for data members.

## Watch test

`clang/test/Contracts/OpenBugs/ctor-pre-static-overload.cpp` (XFAIL), mirrored
in the GCC fork by `g++.dg/contracts/cpp26/open-bug-ctor-pre-static-overload.C`
(`dg-xfail-if`).
