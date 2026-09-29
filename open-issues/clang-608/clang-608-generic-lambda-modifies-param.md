# CLANG-608: A generic lambda in a free function's contract can modify a parameter or the result name

**Kind:** defect (accepts-invalid)
**Status:** Open -- found 2026-09-28 (batch 85, the residue of CLANG-41)
**Affects:** `-fcontracts`; a generic lambda with a by-reference capture in
the precondition or postcondition of a free function (the eagerly parsed path)
**Workaround:** none needed for valid code
**GCC:** correct ("increment of read-only reference")

## Symptom

[`generic-lambda-modifies-param.cpp`](generic-lambda-modifies-param.cpp):
`pre([&](auto k) { return ++i > k; }(0))` and the same on a result name are
accepted.  The non-generic forms are rejected (CLANG-41).

## Cause

CLANG-41 is fixed in `Sema::isUsageAcrossContract`
(`clang/lib/Sema/SemaContract.cpp`) by a branch for the eager path that walks
the lambda scopes opened after the contract.  It skips a generic lambda:
constifying the result name while the generic lambda's body is parsed makes
its instantiation fail to capture it ("reference to local variable 'r'
declared in enclosing context", `Contracts/generic-lambda-free-function-
capture.cpp`), since a generic lambda's captures of the declarator's entities
are rebuilt on instantiation by other means.

Behind both: `ScopeWalker::doIt` returns its moved-from, empty result, so
`getInterveningScopeEntries` never walks and the intervening-scope question
is always answered no.  Returning the real entries trips assertions in
`getInterveningScopeEntries` (`!CSI->isCaptured(OldVD)`,
`VarCtx->isFunctionOrMethod()`) in 10 lambda tests: that code has never run.
Making it work would decide generic and non-generic lambdas alike.

## Watch test

`clang/test/Contracts/OpenBugs/generic-lambda-modifies-param.cpp` (XFAIL),
mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-generic-lambda-modifies-param.C`.
