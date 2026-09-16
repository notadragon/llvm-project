# CLANG-15: `this` in a contract on an out-of-line member definition is rejected, then asserts

**Kind:** defect
**Status:** Open
**Affects:** `-fcontracts`, C++26 and later; any contract predicate naming
`this` -- explicitly or implicitly -- on a member function defined OUT OF
LINE.  Reproduces through the driver, not only `-cc1`.
**Workaround:** define the member in the class, or write the contract only on
the in-class declaration and not on the out-of-line definition.

## Symptom

Valid code is rejected with a diagnostic that is wrong on its face, and the
compiler then aborts:

```
error: invalid use of 'this' outside of a non-static member function
clang: clang/lib/Sema/SemaContract.cpp:1842:
  bool clang::Sema::CheckEquivalentContractSequence(FunctionDecl*, FunctionDecl*):
  Assertion `!NewDecl->getContracts()->isInvalidDecl()' failed.
```

`S::call` is a non-static member function however it is spelled, so
[expr.prim.this]/2 makes `this` available throughout its declaration.  Our
GCC accepts the program, and so does stock g++ 16.2.0 -- both rc=0, measured
2026-09-16.

## Trigger

```cpp
struct S {
  int limit;
  int call(int input) const pre(this->limit >= 0);

  // Accepted: the in-class spelling has always worked.
  int inclass(int input) const pre(this->limit >= 0) { return input; }
};

int S::call(int input) const pre(this->limit >= 0) { return input; }
```

Pinned by
`clang/test/Contracts/OpenBugs/this-in-out-of-line-member-contract.cpp`, which
is XFAILed and carries the in-class control, so a fix that regresses the
working spelling fails the test rather than passing it.

The GCC counterpart,
`gcc/testsuite/g++.dg/contracts/cpp26/this-in-out-of-line-member-contract.C`,
is a plain passing test rather than a mirror watch test: GCC is correct here,
and pinning that it stays correct is what stops a fix on this side being
mirrored into a regression on that one.

## Analysis so far

The assertion is downstream of the diagnostic.  The contract is marked
invalid by the failed `this` lookup, and `CheckEquivalentContractSequence`
asserts that a contract it is asked to compare is not invalid.  So the `this`
handling is the defect and the crash is a consequence -- **fixing the
assertion alone would leave valid code rejected**, which is the trap here.

The narrowing measurement, all at `-cc1 -std=c++26 -fcontracts`:

| shape | result |
|---|---|
| out-of-line definition adds a contract, predicate names `this` | wrong diagnostic, then assert |
| both declarations carry the same contract, predicate names `this` | wrong diagnostic, then assert |
| out-of-line definition adds a contract, predicate does NOT name `this` | correctly diagnosed ("out-of-line definition differs in contract specifier sequence") |
| free function, out-of-line adds a contract | correctly diagnosed |

So the trigger is `this` in the predicate, not contract matching: the third
row takes the same matching path and behaves correctly.

Our install is built with assertions on.  On a build without them the abort
is replaced by whatever an invalid contract does downstream, which is not
obviously safer.

## Why it is open

Found 2026-09-16 while porting our grammar tests onto Chuanqi Xu's
independent Clang contracts implementation, whose declarator test covers this
shape.  Ours did not: the suite tests `this` in a contract on an in-class
definition and on a constructor, never on an out-of-line definition.

Tracked rather than fixed at the user's direction the same day.

OURS, not upstream's -- contracts do not exist in upstream Clang -- so this is
branch work and there is nothing to file.
