# CLANG-551: A `query` member returning `const void*` is treated as the queryable facet

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-b-12)
**Affects:** `-fcontracts-p3400`; a label with a
`const void* query (const void*, std::size_t) const` member
**Workaround:** rename the member, or return `void*`
**GCC:** also treats it as the facet, and then rejects the program

## Symptom

[`query-const-void-return.cpp`](query-const-void-return.cpp):
`labels::queryable_label` requires `query` to return exactly `void*`, and
`!queryable_label<L>` holds, so `query_control_object (&L::key)` should
return null.  Clang uses the member: `r=found`, expected `r=null`.

## Cause

The query-facet detection in `applyLabelFacets`
(`clang/lib/Sema/SemaContract.cpp`) accepts the call when
`getType ()->isVoidPointerType ()`, which is true for any cv-qualified
`void*`.  It should require exactly `void*` (compare with
`Context.VoidPtrTy`).

## Watch test

`clang/test/Contracts/OpenBugs/query-const-void-return.cpp` (XFAIL),
mirrored in the GCC fork.
