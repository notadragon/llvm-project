# CLANG-34: A non-constexpr `allowed_semantics.contains` is silently treated as "no restriction"

**Kind:** defect (accepts-invalid, wrong semantic)
**Status:** Open -- found 2026-09-25 (review round #12, F1-clang10ae#a15;
candidate CD-3 of round #10)
**Affects:** `-fcontracts-p3400`, a label whose `allowed_semantics` member's
`contains` cannot be constant-evaluated (not `constexpr`, or its evaluation
fails)
**Workaround:** make `contains` `constexpr`
**GCC:** same defect

## Symptom

[`non-constexpr-allowed-semantics.cpp`](non-constexpr-allowed-semantics.cpp):
the set's `contains` is not `constexpr` and would allow only `observe`; the
label's `compute_semantic` returns `enforce`.  Accepted with no diagnostic,
and the set is treated as unrestricted.  Positive control: with `contains`
made `constexpr`, the out-of-set result is diagnosed (in CLANG-27's garbled
wording).  A non-constexpr `compute_semantic` is diagnosed: "compute_semantic
facet of assertion-control object 'lab_t' must be usable in a constant
expression".

## Cause

`extractAllowedMask` (`clang/lib/Sema/SemaContract.cpp`) calls
`EvaluateAsConstantExpr` directly and, on failure, returns
`AllContractSemanticsMaskWithExtensions` -- "no restriction".  Every other
facet goes through `evaluateFacetConstant`, whose own doc comment says a
failure must be reported rather than read as "absent", the quietest way to
get this wrong.  Fix: use `evaluateFacetConstant` (facet name
`allowed_semantics`) and treat failure as an error.

## Watch test

`clang/test/Contracts/OpenBugs/non-constexpr-allowed-semantics.cpp` (verify,
XFAIL), mirrored in the GCC fork.
