# CLANG-946: a generic lambda copy-capturing a lambda's result name crashes on instantiation

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/generic-lambda-result-capture-in-lambda-post.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-26; the case comes from EricWF's efcs `contracts-review-20261009` branch (`result-name-generic-lambda-capture.cpp`)
**Stack PR:** S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
auto lam = [](const int v) post(r: [r](auto q) { return r == q; }(v)) { return v; };
```

Assertion in `LocalInstantiationScope::findInstantiationOf` ("declaration not instantiated in this scope") instantiating the generic lambda's call operator.

## Expected

Valid.
