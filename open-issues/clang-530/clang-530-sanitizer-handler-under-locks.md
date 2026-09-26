# CLANG-530: A routed sanitizer runs the violation handler under its locks, so a handler that starts a thread deadlocks

**Kind:** defect (hang)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-d-4)
**Affects:** `-fcontracts-p3100` with ASan or TSan checks routed to the
contract-violation handler; a handler that creates a thread (directly or
through `std::async`, a logging library, ...)
**Workaround:** do not create threads in the handler
**GCC:** has the same defect (identical libsanitizer code)

## Symptom

[`handler_creates_thread.cpp`](handler_creates_thread.cpp), with a handler that starts and joins a helper thread
(`-fcontracts-p3100 -fcontracts-p4298`, check routed as `noexcept_observe`):

```
ASan heap-buffer-overflow:  handler: 1-byte-write-heap-buffer-overflow, then hangs
                            (ASan blocks SIGTERM during the report; SIGKILL, rc 137)
TSan data race:             handler: data-race, then hangs
control, contract_assert:   handler: argc > 5 / handler: helper thread joined / survived
```

Same on GCC.  A handler that logs through a worker thread, or uses
`std::async`, deadlocks the program.  UBSan (`ScopedErrorReportLock`) is
presumably exposed to a handler that waits on another reporting thread (not
measured).

## Cause

`compiler-rt/lib/asan/asan_report.cpp` `ScopedInErrorReport::~ScopedInErrorReport` keeps
`asanThreadRegistry()` locked across `__cxa_contract_violation_sanitizer` on
purpose, so the report populator can render the description.
`compiler-rt/lib/tsan/rtl/tsan_rtl_report.cpp` `OutputReport` calls the handler inside `ReportRace`'s slot,
thread-registry and report locks.  `pthread_create` needs the registry.  Fix:
call the handler after the sanitizer's locks are released -- render the ASan
text eagerly into the populator context (or have the populator take the lock
itself), and for TSan defer the call until the `ScopedReport` is gone.

## Watch test

`clang/test/Contracts/OpenBugs/asan-handler-creates-thread.cpp` and
`tsan-handler-creates-thread.cpp` (XFAIL), mirrored in the GCC fork.
A watchdog thread started before the report turns the hang into exit status
1, so a regression cannot stall the suite.
