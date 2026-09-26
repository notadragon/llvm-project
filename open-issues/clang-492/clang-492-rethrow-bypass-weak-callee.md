# CLANG-492: The rethrowing-local-handler bypass trusts the body of a weak callee

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-10)
**Affects:** `-fcontracts-p3400` with the rethrowing-local-handler bypass (on
by default); a local violation handler that rethrows through a weak (link-time
replaceable) function whose visible body is a pure rethrow
**Workaround:** `-fno-contract-bypass-rethrowing-local-handler`
**GCC:** has the same defect (GCC-500 in that fork)

## Symptom

[`bypass-weak-callee.cpp`](bypass-weak-callee.cpp) defines
`[[gnu::weak, noreturn]] void rethrow_helper() { throw; }` and a handler that
calls it; [`bypass-weak-callee-2.cpp`](bypass-weak-callee-2.cpp) supplies the
strong definition `++logged; throw;`.  Both TUs linked together, at
`-fcontract-evaluation-semantic=observe`:

```
GCC and Clang:                                           logged=0
either, -fno-contract-bypass-rethrowing-local-handler:   logged=1
```

The bypass judges the handler a pure rethrow from the weak body, drops the EH
region around the predicate, and the handler (with the strong definition's
side effect) never runs.

## Cause

`RethrowAnalysis::callOutcome` (`clang/lib/CodeGen/CGContracts.cpp`) follows
`getDirectCallee()` into its body without asking whether that definition is
the one that will run: a callee with `WeakAttr` (weak linkage, or any
interposable definition) can be replaced at link time.  Sibling of CLANG-23.

Fix direction: fail on a callee whose definition is weak or otherwise
interposable (`WeakAttr`, `isWeakImported`, or a linkage that the linker may
override).

## Watch test

`clang/test/Contracts/OpenBugs/rethrow-bypass-weak-callee.cpp` (XFAIL; the
file is compiled twice, once with `-DSECOND_TU` for the strong definition),
mirrored in the GCC fork by
`g++.dg/contracts/cpp26/open-bug-rethrow-bypass-weak-callee.C`, which fails
the same way (`dg-xfail-run-if`).
