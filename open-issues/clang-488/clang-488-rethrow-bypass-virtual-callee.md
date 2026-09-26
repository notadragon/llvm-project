# CLANG-488: The rethrowing-local-handler bypass follows a virtual call to its static callee

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-6)
**Affects:** `-fcontracts-p3400` with the rethrowing-local-handler bypass (on
by default); a local violation handler that rethrows through a virtual call
whose static callee is a pure rethrow but whose dynamic overrider is not
**Workaround:** `-fno-contract-bypass-rethrowing-local-handler`
**GCC:** correct (keeps the handler)

## Symptom

[`bypass-virtual-callee.cpp`](bypass-virtual-callee.cpp), at
`-fcontract-evaluation-semantic=observe`: the handler calls
`g_base.rethrow()`, where `Base::rethrow` is `throw;` and the dynamic type's
`Logger::rethrow` is `++logged; throw;`.

```
Clang:                                                logged=0
Clang -fno-contract-bypass-rethrowing-local-handler:  logged=1
GCC:                                                  logged=1
```

The handler is judged a pure rethrow, the EH region around the predicate is
dropped, and the handler never runs.

## Cause

`RethrowAnalysis::callOutcome` (`clang/lib/CodeGen/CGContracts.cpp`) follows
`CallExpr::getDirectCallee()`, which for a virtual member call is the
statically named method.  The handler itself is checked for `isVirtual()`;
the callees it follows are not.  Sibling of CLANG-23 (walking the arguments
does not fix this one: `g_base` is a pure read).

Fix direction: fail on a `CXXMemberCallExpr` whose method is virtual unless
the call is qualified or devirtualizable.

## Watch test

`clang/test/Contracts/OpenBugs/rethrow-bypass-virtual-callee.cpp` (XFAIL),
mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-rethrow-bypass-virtual-callee.C`.
