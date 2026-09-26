# CLANG-554: A local class in a predicate lambda naming a parameter -> accepted, then a crash

**Kind:** defect (accepts-invalid; crash-on-invalid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-c-18)
**Affects:** `-fcontracts`; a member function of a local class, inside a
lambda in a contract predicate, that names a parameter of the enclosing
function
**Workaround:** none needed for valid code; the code is ill-formed
**GCC:** diagnoses every shape ("use of parameter from containing
function"); the same reference in a function body is diagnosed by Clang too
("reference to local variable 'x' declared in enclosing function")

## Symptom

[`local-class-in-predicate-lambda.cpp`](local-class-in-predicate-lambda.cpp):

- in a precondition (default build): accepted with no diagnostic, also with
  a capture-less `[]`;
- `-DUSE`, the same with `Q{}.m ()` called, `-c`: accepted by Sema, then
  "clang frontend command failed due to signal" in
  `CodeGenFunction::EmitDeclRefLValue`;
- `-DASSERT`, in a `contract_assert` in a body: assertion failure in
  `ScopeWalker::doIt` (`SemaContract.cpp`: `Scopes.size () <=
  FunctionScopes.size () ...`) at `-fsyntax-only`.

## Cause

`Sema::tryCaptureVariable` (`clang/lib/Sema/SemaExpr.cpp`) has contract
carve-outs for a parameter whose DeclContext is not yet a function (a free
function's contract is parsed before its parameters are reparented).  A
reference from a local-class member function reaches that path and is let
through, so the local-class check that `diagnoseUncapturableValueReference`
applies on the ordinary walk (a record context between the use and the
variable) never runs, and no capture is recorded -- hence the CodeGen crash
on a DeclRefExpr with no local.  In a `contract_assert` the contract scope
walk (`ScopeWalker::doIt`) meets the record context and asserts.  Fix
direction: apply the local-class odr-use check before the contract
exemptions, and let `ScopeWalker` stop at a record context.

## Watch test

`clang/test/Contracts/OpenBugs/local-class-in-predicate-lambda.cpp`
(precondition, XFAIL) and `local-class-in-contract-assert-lambda.cpp`
(`contract_assert`, XFAIL); mirrored in the GCC fork as the expected pass
`g++.dg/contracts/cpp26/open-bug-local-class-in-predicate-lambda.C`.
