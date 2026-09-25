# CLANG-477: A noexcept_* semantic in C fails to link

**Kind:** defect
**Status:** Open -- found 2026-09-25 (review round #12, while mirroring GCC-90)
**Affects:** `-fcontracts-p4299 -fcontracts-p4298` in a C compile with
`-fcontract-evaluation-semantic=noexcept_observe` or `noexcept_enforce`
**Workaround:** use `observe`/`enforce` in C
**GCC:** treats `-fcontracts-p4298` as C++-only (warns and ignores it), so
the same program links

## Symptom

[`c-noexcept-semantic-link.c`](c-noexcept-semantic-link.c):

```
undefined reference to `__cxa_contract_violation_pre_noexcept_observe_pf_noexcept'
```

## Cause

The driver accepts `-fcontracts-p4298` for C and C codegen then selects a
C++-ABI noexcept entry point by name.  Either C codegen should route the
noexcept semantics to the C helpers (and the C runtime provide them), or
`-fcontracts-p4298` should be C++-only, as it is in GCC.  Which one is a
design decision for D4299/D4298.

## Watch test

`clang/test/Contracts/OpenBugs/c-noexcept-semantic-link.c` (XFAIL), mirrored
in the GCC fork as an expected pass.
