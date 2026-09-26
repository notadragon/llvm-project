# CLANG-531: MSan observe routing terminates under `halt_on_error=1`, and interceptor reports print stock text first

**Kind:** defect (wrong code / stray output)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-d-5)
**Affects:** `-fcontracts-p3100 -fcontracts-p4298 -fsanitize=memory
-fsanitize-semantic=memory:noexcept_observe`; a run with
`MSAN_OPTIONS=halt_on_error=1`, or any uninitialized-memory use detected by an
MSan interceptor (`write`, `memcmp`, ...) rather than instrumented code
**Workaround:** do not set `halt_on_error` with observe routing
**GCC:** not applicable (GCC has no MSan)

## Symptom

[`msan_observe_interceptor.cpp`](msan_observe_interceptor.cpp) passes an
uninitialized buffer to `write(2)`:

```
no options:          <4 bytes of garbage>Uninitialized bytes in write at offset 0 inside [0x7fff..., 4)
                     handler kind=7 semantic=6 / survived                   (rc 0)
halt_on_error=1:     ... / handler kind=7 semantic=6 / Exiting              (rc 1)
```

The instrumented-code trigger of `Runnable/p3100-msan-route-observe.cpp`
also prints `Exiting` (rc 1) under `halt_on_error=1`.  Routed ASan, UBSan and
TSan decide continue-vs-terminate from the semantic alone, independent of
`*SAN_OPTIONS`.

## Cause

`compiler-rt/lib/msan/msan.cpp` `PrintWarningWithOrigin` routes the report and
returns; continue-vs-terminate is then decided by its callers (the
`__msan_warning*` entry points in `msan.cpp`, `CHECK_UNPOISONED` in
`msan_interceptors.cpp`) from `flags()->halt_on_error`.  `CHECK_UNPOISONED`
also calls `ReportUMRInsideAddressRange` (`msan_report.cpp`), which prints the
stock line, before routing.  Fix: in the routed case decide from the wire
byte (`Die()` for enforce, continue for observe whatever `halt_on_error`
says), and suppress `ReportUMRInsideAddressRange` output when routed.

## Watch test

`clang/test/Contracts/OpenBugs/msan-observe-halt-on-error.cpp` and
`msan-observe-interceptor-stock-text.cpp` (XFAIL).  No GCC mirror: GCC has
no MSan.
