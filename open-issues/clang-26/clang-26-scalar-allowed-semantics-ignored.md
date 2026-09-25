# CLANG-26: An `allowed_semantics` facet holding a single `evaluation_semantic` is ignored

**Kind:** defect (wrong semantic)
**Status:** Open -- found 2026-09-25 (review round #12, R12-7)
**Affects:** `-fcontracts-p3400`, a label whose `allowed_semantics` is
convertible to `evaluation_semantic_set` without being one -- most simply a
single `evaluation_semantic`
**Workaround:** spell it `evaluation_semantic_set{...}`
**GCC:** same defect

## Symptom

The concept asks only that `evaluation_semantic_set({__t.allowed_semantics})`
be valid, and a single `evaluation_semantic` satisfies it (`static_assert`ed in
[`scalar-allowed-semantics-ignored.cpp`](scalar-allowed-semantics-ignored.cpp)).
Clang treats the label as unrestricted: the configured `enforce` stands and
the program aborts, where the facet allows only `observe`.

## Cause

`extractAllowedMask` (`clang/lib/Sema/SemaContract.cpp`) takes
`getAsCXXRecordDecl()` of the member's type and returns "no restriction" when
it is null, as it is for an enumeration.  For a class type it calls
`.contains` on the member's own type, which is right only when that type is
`evaluation_semantic_set` itself.  Build
`evaluation_semantic_set({label.allowed_semantics})` and query that, as the
concept does.

## Watch test

`clang/test/Contracts/OpenBugs/scalar-allowed-semantics.cpp` (XFAIL),
mirrored in the GCC fork.
