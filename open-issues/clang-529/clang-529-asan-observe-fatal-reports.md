# CLANG-529: ASan observe routing continues after fatal reports (deadly-signal loop, OOM and calloc overflow return memory)

**Kind:** defect (wrong code / hang)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-d-3; also g-e-5)
**Affects:** `-fcontracts-p3100 -fcontracts-p4298 -fsanitize=address` with the
address check resolved to `noexcept_observe`
(`-fsanitize-semantic=address:noexcept_observe`, or `-fsanitize-recover=address`);
any report ASan builds as fatal: deadly signal, allocation-size-too-big,
out-of-memory, calloc overflow, and the other allocator reports
**Workaround:** route the address check as `noexcept_enforce`
**GCC:** has the same defect (identical libsanitizer code)

## Symptom

[`asan_observe_fatal_reports.cpp`](asan_observe_fatal_reports.cpp) and
[`asan-fatal-observe-calloc.cpp`](asan-fatal-observe-calloc.cpp), the handler
stopping the program on its third call:

```
segv:    AddressSanitizer:DEADLYSIGNAL / handler 1: null-deref
         AddressSanitizer:DEADLYSIGNAL / handler 2: null-deref / ... (loops)
big:     handler 1: allocation-size-too-big / handler 2: out-of-memory
         AddressSanitizer:DEADLYSIGNAL / handler 3: null-deref
calloc:  handler #1: calloc-overflow, then calloc returns a non-null pointer
         to the wrapped size (LeakSanitizer then reports it)
dfree:   handler 1: double-free / main continued after fatal report
```

A deadly signal returns into the faulting instruction and re-faults forever.
The allocator returns from a report its caller assumes never returns
(`malloc(1 << 42)` returns null to code that expects success; `calloc` with
an overflowing product allocates the wrapped size, where C requires null).
Double-free continuing matches stock recover mode; whether that is wanted is
a separate decision.

## Cause

`compiler-rt/lib/asan/asan_report.cpp` `ScopedInErrorReport::~ScopedInErrorReport`,
routed branch: for `kContractRouteObserve` it resets the error and returns,
whatever `halt_on_error_` / `fatal` the report was constructed with.  Every
non-address report (deadly signal, OOM, allocation-size-too-big, calloc
overflow, ...) carries the address wire byte, and its callers
(`AsanOnDeadlySignal`, `Allocator::Allocate` / `Calloc`, `OPERATOR_NEW_BODY`)
cannot continue.  Allocator failures are not core-language undefined
behaviour, so routing them at all is questionable.  Fix: for a report
constructed `fatal`, run the handler and then `Die()`; or route only the
address-check error kinds and leave the rest on the stock path.

## Watch test

`clang/test/Contracts/OpenBugs/asan-observe-fatal-segv.cpp`,
`asan-observe-fatal-oom.cpp` and `asan-observe-fatal-calloc.cpp` (XFAIL),
mirrored in the GCC fork.  Each passes when the program terminates non-zero
with at most one handler call, so either fix satisfies it.
