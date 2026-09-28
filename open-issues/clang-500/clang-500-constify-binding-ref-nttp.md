# CLANG-500: Structured bindings that are not tuple-like are not constified in a predicate

**Kind:** defect (accepts invalid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-1).
Reference template parameters fixed 2026-09-28 (batch 84); the binding half
is held on DECISIONS.md M4: `Contracts/constification.cpp` expects
`auto [a, b] = x; contract_assert(++a);` to be accepted.
**Affects:** `-fcontracts`; a structured binding (array or aggregate form, by
value or by reference) or a template parameter of reference type named in a
precondition, postcondition or `contract_assert` predicate
**Workaround:** none needed for valid code; invalid modifications are silently
accepted
**GCC:** correct (all six shapes diagnosed)

## Symptom

[`constify-binding-ref-nttp.cpp`](constify-binding-ref-nttp.cpp):

```
Clang:  only c1 (`int& r = x; contract_assert(++r > 0);`) is diagnosed;
        ++a on `auto [a, b] = P{}`, `auto& [a] = arr`, `(b = 1)` on
        `auto& [a, b] = p`, and ++R for `template <int& R>` in a pre and in
        a body contract_assert (before and after instantiation) are accepted
GCC:    error: increment of read-only location '(const int)a'   (all six)
```

This is also line #9 of the standard's own [expr.prim.id.unqual] example.

## Cause

`Sema::getContractConstification` (`clang/lib/Sema/SemaContract.cpp`):

- `if (!Bound->getHoldingVar()) return CC_None;` in the `BindingDecl` case
  excludes every binding that is not tuple-like, although the paragraph
  covers "a structured binding ... whose corresponding variable is declared
  outside of C" with no such restriction.
- A `NonTypeTemplateParmDecl` of reference type falls through every case to
  `CC_None`, and the instantiated `SubstNonTypeTemplateParmExpr` is not
  looked at either.

Reached from `BuildDeclarationNameExpr` (`clang/lib/Sema/SemaExpr.cpp`).

Fix direction: constify every `BindingDecl` that passed the "declared outside
of C" checks; constify a reference NTTP when it is named and when it is
substituted.

## Watch test

`clang/test/Contracts/OpenBugs/constify-structured-binding.cpp` and
`clang/test/Contracts/OpenBugs/constify-ref-nttp.cpp` (both XFAIL), mirrored in
the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-constify-binding-ref-nttp.C`.

## Held fix (2026-09-28)

Dropping `if (!Bound->getHoldingVar()) return CC_None;` fixes every binding
shape (the watch test XPASSes) and breaks only `Contracts/constification.cpp`,
namespace `DecompDecl`, whose `contract_assert(++a)` on an aggregate binding
has no expected diagnostic.  Held per DECISIONS.md M4.
