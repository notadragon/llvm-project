# CLANG-608: A generic lambda in a contract can modify a parameter or the result name

**Kind:** defect (accepts-invalid)
**Status:** Open -- found 2026-09-28 (batch 85, the residue of CLANG-41)
**Affects:** `-fcontracts`; a generic lambda with a by-reference capture in
the precondition or postcondition of a function (all of which are late-parsed
since CLANG-519, 2026-09-29)
**Workaround:** none needed for valid code
**GCC:** correct ("increment of read-only reference")

## Symptom

[`generic-lambda-modifies-param.cpp`](generic-lambda-modifies-param.cpp):
`pre([&](auto k) { return ++i > k; }(0))` and the same on a result name are
accepted.  The non-generic forms are rejected (CLANG-41).

## Cause

A by-reference capture in a non-generic lambda in a predicate is rejected by
way of the capture (`Capture::ContractLoc`).  Whether a name used inside a
lambda there crosses the contract is otherwise decided by
`Sema::isUsageAcrossContract` (`clang/lib/Sema/SemaContract.cpp`) through
`getInterveningContractEntry`, and `ScopeWalker::doIt` returns its
moved-from, empty result, so `getInterveningScopeEntries` never walks and the
question is always answered no.  A generic lambda's captures of the
function's entities are rebuilt on instantiation, and nothing marks them.

Returning the real entries trips assertions in `getInterveningScopeEntries`
(`!CSI->isCaptured(OldVD)`, `VarCtx->isFunctionOrMethod()`) in 10 lambda
tests: that code has never run.  Making it work would decide generic and
non-generic lambdas alike, and CLANG-610 (the result name's diagnostic in a
late-parsed contract) with them.  (CLANG-41 was fixed by a branch for the
eager path that walked the lambda scopes opened after the contract, skipping
generic lambdas; CLANG-519 made every function's contracts late-parsed and
that branch was removed.)

## Watch test

`clang/test/Contracts/OpenBugs/generic-lambda-modifies-param.cpp` (XFAIL),
mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-generic-lambda-modifies-param.C`.
