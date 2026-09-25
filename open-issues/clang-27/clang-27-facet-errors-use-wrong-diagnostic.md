# CLANG-27: Two P3400 label errors print as nonsense

**Kind:** defect (wrong diagnostic)
**Status:** Open -- found 2026-09-25 (review round #12, R12-8); first recorded
as finding CA-4 of round #10 (`final-passes/clang-review-10a.md` in
`notadragon_wg21`) and never applied
**Affects:** `-fcontracts-p3400`, a label whose `allowed_semantics` is empty,
or whose `compute_semantic` returns a semantic outside it
**Workaround:** none needed; the error is right, only its text is wrong
**GCC:** correct ("`compute_semantic` result is not in the allowed evaluation
semantics")

## Symptom

[`facet-errors-use-wrong-diagnostic.cpp`](facet-errors-use-wrong-diagnostic.cpp):

```
error: value of type compute_semantic result is not in the allowed evaluation
semantics is not contextually convertible to 'bool'
```

## Cause

`applyLabelFacets` (`clang/lib/Sema/SemaContract.cpp`) reports both errors
through `diag::err_typecheck_bool_condition` ("value of type %0 is not
contextually convertible to 'bool'") and streams an English sentence in as
`%0`.  The two conditions need diagnostics of their own in
`DiagnosticSemaKinds.td`, naming the label type -- and, for the second, the
semantic returned.

## Watch test

`clang/test/Contracts/OpenBugs/facet-errors-use-wrong-diagnostic.cpp`
(XFAIL), mirrored in the GCC fork as an expected pass.
