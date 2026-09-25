# CLANG-55: -Wno-contracts does not cover -Wcontract-invalid-label-facet

**Kind:** defect (wrong warning grouping)
**Status:** Open -- found 2026-09-25 (review round #12, F2-clang10fj#80)
**Affects:** `-Wno-contracts` / `-Wcontracts` with `-fcontracts-p3400`
**Workaround:** add `-Wno-contract-invalid-label-facet`
**GCC:** no counterpart: GCC has no `-Wcontracts` umbrella
("unrecognized command-line option '-Wcontracts'")

## Symptom

[`wno-contracts-invalid-label-facet.cpp`](wno-contracts-invalid-label-facet.cpp),
with `-Wno-contracts`, still warns:

```
warning: assertion-control object 'nonconst_t' does not provide the handle_contract_violation facet because that member is not 'const' [-Wcontract-invalid-label-facet]
```

`-Wno-contract-invalid-label-facet` silences it.

## Cause

`clang/include/clang/Basic/DiagnosticGroups.td`: the umbrella
`def ContractWarning : DiagGroup<"contracts", [ContractViolation,
ContractConfiguration]>` omits `ContractInvalidLabelFacet`, defined just above
it.  (Same place: the record is misnamed `ContractWarning` and there is a
stray double blank line -- cleanups, not part of this defect.)

## Watch test

`clang/test/Contracts/OpenBugs/wno-contracts-invalid-label-facet.cpp` (XFAIL).
No GCC mirror (no umbrella flag there).
