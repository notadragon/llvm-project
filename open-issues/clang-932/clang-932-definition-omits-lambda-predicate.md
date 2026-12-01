# CLANG-932: a definition omitting contracts whose predicate passes a lambda to a template is rejected

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/definition-omits-lambda-predicate.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-12; the case comes from EricWF's efcs `contracts-review-20261009` branch (`contracts-redeclaration-ownership.cpp`, `redeclaration-ownership.cpp`)
**Stack PR:** S2/S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
template <class F> bool call(F f, int v) { return f(v); }
int n(int x) pre(call([](int v) { return v > 0; }, x));
int n(int y) { return y; }
```

"no viable conversion from '(lambda)' to '(lambda)'": the copy of the contracts made for the definition (bound to its own parameters) rebuilds the lambda as a new closure type, which the specialization deduced from the original cannot accept.

## Expected

Valid: the definition omits the contracts.  Bears on notadragon_wg21 DECISIONS.md E228.2 (remap parameters during constant evaluation and CodeGen instead of copying).
