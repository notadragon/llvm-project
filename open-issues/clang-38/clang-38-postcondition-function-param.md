# CLANG-38: The postcondition parameter rule mistakes a function pointer for a function type

**Kind:** defect (rejects-valid, and wrong diagnostic)
**Status:** Open, ready to fix (DECISIONS.md M5, answered 2026-09-29: a --
test `isFunctionType()`, and change both pinning tests to "must be declared
const") -- found 2026-09-25 (review round #12, C-bugtrail#62,
F1-clang10ae#b29)
**Affects:** `-fcontracts`; a postcondition that odr-uses a parameter of
function or function-pointer type
**Workaround:** for the rejects-valid case, pass the function by reference
(`int (&g)()`)
**GCC:** accepts `int (*const g)()`; gives "must be const" for both
`int (*g)()` and `int g()`

## Symptom

[`postcondition-function-param.cpp`](postcondition-function-param.cpp):

```
f2: error: parameter 'g' referenced in contract postcondition cannot have a function type
f4: error: parameter 'g' referenced in contract postcondition must be declared const
f5: error: parameter 'g' referenced in contract postcondition cannot have a function type
```

`f5` is well formed (const, pointer type) and is rejected.  `f2` and `f4`
are ill formed but get each other's reason: `f2` has pointer type and is not
const; `f4` is declared with function type (the rule means the declared type,
as it does for arrays -- after adjustment no parameter has either).

Two existing tests pin the wrong message for the `f2` shape:
`clang/test/Contracts/postcondition-param-and-capture-diagnostics.cpp`
(`test_function`, lines 29-30) and
`clang/test/Contracts/postcondition-param-lambda.cpp` (`function`, lines
24-25).  Both expect "cannot have a function type" for `int (*f)()`; they
must change to "must be declared const" with the fix.

## Cause

`ParamReferenceChecker::classifyDiagnosableParmVar`
(`clang/lib/Sema/SemaContract.cpp`) tests
`PVD->getOriginalType()->isFunctionPointerType()` for the function-type case.
The original type of `int g()` is the function type `int()`, which is not a
function pointer, so it falls through to the const test; the original type
of `int (*g)()` is a function pointer, const or not, so it is always reported
as a function type.  The test should be `isFunctionType()`.

## Watch test

`clang/test/Contracts/OpenBugs/postcondition-const-function-pointer-param.cpp`
(rejects-valid) and `.../postcondition-function-param-reason.cpp` (wrong
reasons), both XFAIL; mirrored in the GCC fork as expected passes (the GCC
reason mirror covers only `int (*g)()`, since GCC says "must be const" for
`int g()` too).
