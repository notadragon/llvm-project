# CLANG-490: The rethrowing-local-handler bypass treats a volatile read as pure

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-8)
**Affects:** `-fcontracts-p3400` with the rethrowing-local-handler bypass (on
by default); a local violation handler that reads a volatile object (or, by
the same path, any non-local variable) before rethrowing
**Workaround:** `-fno-contract-bypass-rethrowing-local-handler`
**GCC:** correct (keeps the catch; with the read removed GCC's bypass does drop
it, so its analysis is active and refuses for the right reason)

## Symptom

[`bypass-volatile-read.cpp`](bypass-volatile-read.cpp): the handler body is
`touched; throw;` with `volatile int touched`.  A volatile access is
observable behaviour ([intro.abstract]), so the handler has to run.  The read
cannot be seen from inside the program, so the probe inspects `f`:

```
Clang IR for f:           call   @_Z4boomv()     (no EH region)
Clang, bypass off:        invoke @_Z4boomv()
GCC asm for f:            __cxa_begin_catch present (1); 0 with the read deleted
```

## Cause

`RethrowAnalysis::eval` (`clang/lib/CodeGen/CGContracts.cpp`) returns a pure
unknown value for any `DeclRefExpr` to a variable it does not track, globals
and volatile-qualified objects included.

Fix direction: treat a volatile-qualified glvalue read (or, more simply, any
read of a non-local) as impure.

## Watch test

`clang/test/Contracts/OpenBugs/rethrow-bypass-volatile-read.cpp` (XFAIL; an IR
FileCheck for `invoke`), mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-rethrow-bypass-volatile-read.C` (scans for
`__cxa_begin_catch`).
