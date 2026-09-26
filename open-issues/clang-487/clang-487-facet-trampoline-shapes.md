# CLANG-487: The local-handler and query trampolines assert or skip for facet shapes the label concepts admit

**Kind:** defect (ICE + wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-5)
**Affects:** `-fcontracts-p3400`; a label whose `handle_contract_violation`
or `query` is not a plain non-template member with exactly the canonical
parameter and result types
**Workaround:** declare the facet with the canonical signature
(`void|violation_handled handle_contract_violation (const contract_violation&) const`,
`void* query (const void*, std::size_t) const`), non-template
**GCC:** correct -- calls the facet once for all six shapes

## Symptom

[`trampoline-facet-shapes.cpp`](trampoline-facet-shapes.cpp), `-DCASE=N`,
observe.  Every shape satisfies `local_violation_label` / `queryable_label`;
GCC prints `local=1` for all six.  Clang (assertions build):

| N | shape | Clang |
|---|---|---|
| 1 | `handle_contract_violation (this lab_t, const contract_violation&)` | `Calling a function with bad signature!` |
| 2 | `handle_contract_violation (const contract_violation&, int k = 1) const` | `Calling a function with bad signature!` |
| 3 | `template <class V> handle_contract_violation (const V&) const` | `local=0` (never called) |
| 4 | returns a class convertible to `violation_handled` | `Invalid cast!` (CastInst::Create) |
| 5 | `query (const void*, unsigned) const` | `Calling a function with a bad signature!` (param type) |
| 6 | `query (const void*, auto) const` | `local=0` (never called) |

## Cause

`clang/lib/CodeGen/CGContracts.cpp`: `getOrCreateLocalHandlerTrampoline` and
`getOrCreateQueryTrampoline` build the IR call to the facet by hand, with a
fixed argument list (implicit object pointer plus the canonical arguments)
and an integer cast of the result.  Nothing does overload resolution,
default-argument materialization, argument conversion or result conversion,
and an explicit object parameter changes the lowered signature.  The facet
itself is found by `findLabelMethod` / `findDirectMethod`, which iterate
`RD->methods()` and so never see a member template.  The compute_semantic
facet had the same root pattern and now builds its call through overload
resolution (buildSemanticFacetArg in SemaContract.cpp).  Fix
direction: have Sema build the facet call as an AST `CallExpr` against an
opaque label object and store it with the label; the trampoline then emits
that expression, and `findLabelMethod`'s hand-rolled lookup goes away.

## Watch test

One XFAIL file per shape in `clang/test/Contracts/OpenBugs/`:
`trampoline-handler-explicit-object.cpp`, `trampoline-handler-default-arg.cpp`,
`trampoline-handler-member-template.cpp`,
`trampoline-handler-convertible-result.cpp`,
`trampoline-query-unsigned-index.cpp`, `trampoline-query-generic-index.cpp`.
Mirrored in the GCC fork by one expected-pass test covering all six,
`g++.dg/contracts/cpp26/open-bug-trampoline-facet-shapes.C`.
