# CLANG-521: -fcontracts-p3850 -fno-contracts-pNNNN leaves the sub-feature on

**Kind:** defect
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-10; also
g-d-20)
**Affects:** the `-fcontracts-p3850` umbrella combined with any explicit
`-fno-contracts-pNNNN`, in either order
**Workaround:** list the wanted per-paper flags instead of the umbrella
**GCC:** correct -- the explicit `-fno-` wins in either order
(LangEnabledBy semantics)

## Symptom

[`drv-umbrella-overrides-fno-subflag.cpp`](drv-umbrella-overrides-fno-subflag.cpp),
`-std=c++26 -fcontracts-p3850 -fno-contracts-p3400`:

```
Clang:  labels compile; __cpp_contracts_labels 202606L (both flag orders, driver and cc1)
        -### forwards "-fcontracts-p3850" only
GCC:    error: assertion-control labels require '-fcontracts-p3400'; no __cpp_contracts_labels
```

`SanitizerArgs` does honour `-fno-contracts-p3100` against the umbrella, so
with P3100 the driver and cc1 disagree about whether sanitizer routing is on.

## Cause

Two halves, both needed:

- Driver: `Clang::ConstructJob` (`clang/lib/Driver/ToolChains/Clang.cpp`)
  renders each sub-flag with `addOptInFlag`, which forwards only the positive
  form, so the `-fno-` never reaches cc1.
- cc1: `ParseLangArgs` (`clang/lib/Frontend/CompilerInvocation.cpp`) sets
  every sub-flag from `Opts.ContractsP3850` unconditionally.

Fix direction: forward the last of each pair (`addLastArg`), and in cc1 let
the umbrella set only sub-flags not given explicitly
(`Args.hasFlag(pos, neg, P3850)`).  CLANG-54 is the sibling (a cancelled
sub-flag still counts for the `-fcontracts` implication).

## Watch test

`clang/test/Contracts/OpenBugs/umbrella-fno-subflag.cpp` (cc1, both orders)
and `umbrella-fno-subflag-driver.cpp` (driver `-###` and end-to-end), both
XFAIL, mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-umbrella-fno-subflag.C`.
