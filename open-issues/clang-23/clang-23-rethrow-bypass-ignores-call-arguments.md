# CLANG-23: The rethrowing-local-handler bypass ignores the arguments of the calls it follows

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12, R12-1)
**Affects:** `-fcontracts-p3400` with the rethrowing-local-handler bypass
(on by default); a local violation handler whose rethrow is reached through
a call that has an observable argument or implicit object argument
**Workaround:** disable the bypass
**GCC:** has the same defect

## Symptom

[`rethrow-bypass-ignores-call-arguments.cpp`](rethrow-bypass-ignores-call-arguments.cpp),
at `-fcontract-evaluation-semantic=observe`, prints `logged=0`: the handler's
`rethrow_helper (log_it ())` is judged a pure rethrow, the EH region around the
predicate is dropped, and the handler never runs.

## Cause

The rethrow analysis in `clang/lib/CodeGen/CGContracts.cpp` (the
`RethrowOutcome` walk, ~1845-2360) follows a call into its callee.  It looks at
the call's arguments only to map the violation parameter across the call and
to recognise `std::rethrow_exception (std::current_exception ())`.  It never
evaluates them for side effects, and the same goes for the implicit object
argument.  Each argument has to be walked, with the analysis failing on any
impure one, before the callee is followed.

## Watch test

`clang/test/Contracts/OpenBugs/rethrow-bypass-call-arguments.cpp` (XFAIL),
mirrored in the GCC fork.
