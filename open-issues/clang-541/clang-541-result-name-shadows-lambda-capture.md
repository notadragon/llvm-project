# CLANG-541: A postcondition result name that conflicts with a lambda capture is accepted

**Kind:** defect (accepts-invalid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-a-2)
**Affects:** a postcondition on a lambda whose result name is also the name
of one of the lambda's captures
**Workaround:** none needed for valid code; pick a different result name
**GCC:** misses this too, and also misses the parameter conflict on a
non-defining declaration and under `ignore` (stock GCC as well)

## Symptom

[`result-name-shadows-lambda-capture.cpp`](result-name-shadows-lambda-capture.cpp):
[basic.scope.scope] makes a result name that potentially conflicts with a
declaration in the nearest enclosing lambda scope ill-formed.
`[x = 1] (int y) post (x: x > 0)` compiles with no diagnostic.  The
parameter conflict, `int g (int r) post (r: r > 0);`, is diagnosed ("declaration
of result name 'r' shadows parameter") under every semantic and on a
non-defining declaration.

## Cause

`Sema::ActOnResultNameDeclarator` (`clang/lib/Sema/SemaContract.cpp`) looks
the name up and diagnoses only a `ParmVarDecl` result; its own FIXME says
"Diagnose lookup conflicts with lambda captures".  An init-capture's
`VarDecl` is not a `ParmVarDecl`, so it is ignored.  Checking the enclosing
`LambdaScopeInfo`'s captures by name would close it.

## Watch test

`clang/test/Contracts/OpenBugs/result-name-shadows-lambda-capture.cpp`
(XFAIL); `result-name-shadows-parameter.cpp` is the expected-pass mirror of
the GCC half.  GCC mirror:
`gcc/testsuite/g++.dg/contracts/cpp26/open-bug-result-name-shadows-parameter.C`.
