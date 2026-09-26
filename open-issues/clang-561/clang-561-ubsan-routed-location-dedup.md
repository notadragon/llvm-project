# CLANG-561: A routed UBSan check calls the handler only for the first violation at a source location

**Kind:** defect
**Status:** Open -- found 2026-09-25 (review round #12, fan-out g-e-4)
**Affects:** `-fcontracts-p3100` with any `-fsanitize=` UBSan check routed to
the contract-violation handler at an observe semantic; a check site reached
more than once.  Also: a `UBSAN_OPTIONS` suppressions file silently drops a
routed contract violation
**Workaround:** use the P3100 CodeGen check (no `-fsanitize=`) for checks it
covers
**GCC:** has the same defect (the routed UBSan runtime is shared)

## Symptom

[`ubsan-routed-dedup.cpp`](ubsan-routed-dedup.cpp) overflows at one site
three times under routed `signed-integer-overflow:noexcept_observe`:
`calls=1`.  The same program with the P3100 check and no `-fsanitize=`
prints `calls=3`.  A contract assertion is evaluated on every execution; each
violation must call the handler.

## Cause

`compiler-rt/lib/ubsan/ubsan_handlers.cpp`: each handler takes
`Data->Loc.acquire()` (which disables the location after the first report)
and returns early when `ignoreReport` says the location is disabled or the PC
is suppressed, before a `ScopedReport` exists, so the routing in
`ScopedReport::ScopedReport` (`ubsan_diag.cpp`) never sees the repeats.  ASan
already drops its per-PC dedup when routed (`asan_report.cpp`,
`SuppressErrorReport`).  `ignoreReport` should consult the routed wire byte
first and, when routed, skip the location dedup and the suppressions.

## Watch test

`clang/test/Contracts/OpenBugs/ubsan-routed-dedup.cpp` (XFAIL), mirrored in
the GCC fork.
