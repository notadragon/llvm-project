# CLANG-605: A generic lambda in a free function's contract does not capture a parameter or result name

**Kind:** defect (crash; also rejects valid)
**Status:** Open -- found 2026-09-27
**Affects:** `-fcontracts`; a generic lambda with a capture-default in the
precondition or postcondition of a non-member function that names a
parameter or the result binding
**Workaround:** a non-generic lambda, or an explicit capture
**GCC:** correct

## Symptom

[`generic-lambda-free-function.cpp`](generic-lambda-free-function.cpp):
naming the parameter (`h`) crashes CodeGen
(`isa<BlockDecl>(CurCodeDecl)` in `EmitDeclRefLValue`); naming the result
name (`f`) is rejected with "reference to local variable 'r' declared in
enclosing context".  The same lambdas in a member function's contract, and
non-generic lambdas anywhere, work.

## Cause

A free function's contracts are parsed off the declarator, while its
parameters and result names still have the enclosing namespace as their
DeclContext.  In a generic lambda a reference is a potential capture
(`DoMarkPotentialCapture`, `clang/lib/Sema/SemaExpr.cpp`), recorded only for
an entity whose DeclContext is a function, so none is recorded; when the
call operator is instantiated no new capture may be added, and the
reference is left uncaptured (parameter) or diagnosed (result name).

Fix direction: record the potential capture for a parameter or result name
of the function whose contract is being parsed, and let
`getStackIndexOfNearestEnclosingCaptureReadyLambda`
(`clang/lib/Sema/SemaLambda.cpp`) treat that pending function as the
entity's scope.

## Watch test

`clang/test/Contracts/OpenBugs/generic-lambda-free-function-capture.cpp`
(XFAIL), mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-generic-lambda-free-function-capture.C`.
