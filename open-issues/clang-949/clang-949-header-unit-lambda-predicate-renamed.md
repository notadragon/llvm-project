# CLANG-949: renamed-parameter lambda predicates in two header units do not merge

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/header-unit-lambda-predicate-renamed.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-29; the case comes from EricWF's efcs `contracts-review-20261009` branch (`Modules/contracts-mismatch-headers.cpp`)
**Stack PR:** S2 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
// a.h: int f(int x) pre([x] { return x > 0; }());
// b.h: int f(int y) pre([y] { return y > 0; }());
// both built as header units and imported
```

"'(lambda at a.h:2:18)' has different definitions in different modules; first difference is ... method 'operator()' with body".  Identical spellings merge.

## Expected

First declarations in different translation units must have the same contract specifiers compared as by the ODR except for renaming of parameters ([dcl.contract.func]); renaming the captured parameter keeps them the same.  The diagnostic is upstream's ODR check of the closure type, reached because the predicates' lambdas are compared as ordinary lambdas.  notadragon_wg21 DECISIONS.md E228.4 (a redeclaration repeating a predicate containing a lambda is rejected) concerns redeclarations in one translation unit; whether it is meant to reach this cross-TU case is for the user.
