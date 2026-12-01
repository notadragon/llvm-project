# CLANG-945: a copy-captured result name has a non-const member

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/result-name-copy-capture-decltype.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-25; the case comes from EricWF's efcs `contracts-review-20261009` branch (`result-name-generic-lambda-capture.cpp`)
**Stack PR:** S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
int f() post(r: [r] { static_assert(__is_same(decltype((r)), const int &)); return true; }()) { return 1; }
```

`decltype((r))` is `int&`.

## Expected

`const int&`: the result name is an lvalue of type `const int` ([dcl.contract.res]), so the capture's member is const.
