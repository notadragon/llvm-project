# CLANG-523: -fcontracts-p4299 in a C++ compile forwards the contract configuration twice

**Kind:** defect
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-12)
**Affects:** C++ compiles with `-fcontracts-p4299` (supported per
DECISIONS.md A6) and any of `-fcontract-evaluation-semantic=`,
`-fcontract-configuration-file=`, `-fcontract-configuration=`,
`-fcontract-group-evaluation-semantic=`
**Workaround:** drop `-fcontracts-p4299` from C++ compiles
**GCC:** n/a -- GCC ignores `-fcontracts-p4299` in C++ (GCC-99) and reports
each configuration diagnostic once

## Symptom

[`drv-p4299-cxx-duplicate-config.cpp`](drv-p4299-cxx-duplicate-config.cpp)
with [`drv-p4299-cxx-duplicate-config.json`](drv-p4299-cxx-duplicate-config.json)
(an unknown `match` key):

```
$ clang++ -std=c++26 -fcontracts-p4299 -fcontract-configuration-file=drv-p4299-cxx-duplicate-config.json -fsyntax-only ...
warning: unknown key 'bogus' in 'match' object in contract configuration from ... [-Wcontract-configuration]
warning: unknown key 'bogus' in 'match' object in contract configuration from ... [-Wcontract-configuration]
```

`-###` shows `-fcontract-evaluation-semantic=`,
`-fcontract-configuration-file=` and `-fcontract-group-evaluation-semantic=`
each passed to cc1 twice.  Without `-fcontracts-p4299` each is passed once.

## Cause

`Clang::ConstructJob` (`clang/lib/Driver/ToolChains/Clang.cpp`): the C++
contracts block and the "D4299: C contracts support" block each render the
same configuration arguments, and both run for a C++26 compile with
`-fcontracts-p4299`.

Fix direction: render the configuration once, when either C++ contracts or
P4299 is on.

## Watch test

`clang/test/Contracts/OpenBugs/p4299-cxx-duplicate-config.cpp` (XFAIL; `-###`
+ FileCheck, one RUN per option; the same RUNs without `-fcontracts-p4299`
pass).  No GCC mirror: GCC's driver does not re-render these options, and a
repeated diagnostic is invisible to DejaGnu (a single `dg-warning` prunes
every repeat on its line).
