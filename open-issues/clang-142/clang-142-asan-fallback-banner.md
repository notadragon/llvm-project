# CLANG-142: a routed ASan report falling back to stock loses its banner line

**Status:** Open.
**Kind:** defect.
**Affects:** measured 2026-09-30 at `e551cc96e842`.  Not reachable on GCC,
whose driver links the contracts runtime for `-fcontracts-p3100` in C.
**Watch test:** `clang/test/Contracts/OpenBugs/asan-fallback-banner.c`.

## Reproducer

    $ clang -std=c23 -g -fsanitize=address -fsanitize-recover=address \
        -fcontracts-p3100 -fcontracts-p4298 t.c     # a heap overflow
    $ ./a.out
    ==N==ERROR: AddressSanitizer: heap-buffer-overflow ...

The stock report's first line, the `=====...` banner, is missing.

## Why it happens

In C without `-fcontracts-p4299` the driver emits the routing descriptor but
links no contracts runtime, so there is no handler to route to and the stock
report is printed as a fallback; the routed path has already suppressed the
banner (`asan_report.cpp`, `ScopedInErrorReport`) by then.  Two fixes are
possible, and both may be wanted: print the banner once the fallback is
known, and link the contracts runtime for `-fcontracts-p3100` in C, as GCC
does, so that the report reaches the default handler.
