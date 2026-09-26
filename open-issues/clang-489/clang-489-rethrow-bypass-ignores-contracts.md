# CLANG-489: The rethrowing-local-handler bypass ignores the contracts of the handler and of the callees it follows

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-7)
**Affects:** `-fcontracts-p3400` with the rethrowing-local-handler bypass (on
by default); a local violation handler that has its own precondition or
postcondition, or that rethrows through a callee that has one
**Workaround:** `-fno-contract-bypass-rethrowing-local-handler`
**GCC:** correct (keeps the handler)

## Symptom

At `-fcontract-evaluation-semantic=observe`, with `log_it()` a predicate that
counts its evaluations:

| reproducer | shape | Clang | Clang, bypass off | GCC |
|---|---|---|---|---|
| [`bypass-callee-contract.cpp`](bypass-callee-contract.cpp) | handler calls `[[noreturn]] void rethrow_helper() pre(log_it()) { throw; }` | `logged=0` | `logged=1` | `logged=1` |
| [`bypass-handler-own-pre.cpp`](bypass-handler-own-pre.cpp) | handler has `pre(log_it())`, body `throw;` | `logged=0` | `logged=1` | `logged=1` |

The handler is judged a pure rethrow, the EH region around the predicate is
dropped, and the precondition never runs.

## Cause

`RethrowAnalysis::callOutcome` and `contractLocalHandlerAlwaysRethrows`
(`clang/lib/CodeGen/CGContracts.cpp`) walk only `getBody()` of the handler and
of each followed callee; calling a function that has contracts also evaluates
them.  Sibling of CLANG-23.

Fix direction: fail if the handler or a followed callee `hasContracts()`.

## Watch test

`clang/test/Contracts/OpenBugs/rethrow-bypass-callee-precondition.cpp` and
`rethrow-bypass-handler-precondition.cpp` (each XFAIL), mirrored in the GCC
fork by the expected passes
`g++.dg/contracts/cpp26/open-bug-rethrow-bypass-callee-precondition.C` and
`open-bug-rethrow-bypass-handler-precondition.C`.
