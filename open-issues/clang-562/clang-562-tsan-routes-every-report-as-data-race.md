# CLANG-562: TSan routing sends every report type to the handler as "data-race", including a non-UB lock-order inversion

**Kind:** defect
**Status:** Open -- found 2026-09-25 (review round #12, fan-out g-e-6)
**Affects:** `-fcontracts-p3100 -fsanitize=thread` with the thread check
routed; any TSan report that is not a data race -- lock-order inversion,
thread leak, mutex misuse, signal-unsafe call, errno in a signal handler
**Workaround:** `TSAN_OPTIONS=detect_deadlocks=0` (and the matching options
for the other report kinds), or do not route TSan
**GCC:** has the same defect (the routed TSan runtime is shared)

## Symptom

[`tsan-lock-order.cpp`](tsan-lock-order.cpp) takes two mutexes in both orders
on one thread -- not undefined behaviour, and it cannot deadlock.  Routed at
`thread:noexcept_enforce` it prints
`handler: comment=data-race report=ThreadSanitizer: data race` and terminates
(exit 66).  Stock TSan warns `lock-order-inversion (potential deadlock)` and
the program completes normally.

## Cause

`compiler-rt/lib/tsan/rtl/tsan_rtl_report.cpp:OutputReport`: the P3100
routing block ignores `rep->typ` and sends every `ReportType` to
`__cxa_contract_violation_sanitizer` with the comment `"data-race"`; the
populator returns the fixed `"ThreadSanitizer: data race"`.  Only the kinds
that are undefined behaviour (`ReportTypeRace` and its variants) should be
routed; the comment should come from `rep->typ` (`tsan_debugging.cpp`
already maps each type to a name).

## Watch test

`clang/test/Contracts/OpenBugs/tsan-lock-order-routed.cpp` (XFAIL), mirrored
in the GCC fork.
