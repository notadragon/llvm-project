# CLANG-943: a lambda's own local is treated as captured in a deduced-return postcondition

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/deduced-post-lambda-local.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-23; the case comes from EricWF's efcs `contracts-review-20261009` branch (`Runnable/result-name-capture.cpp`)
**Stack PR:** S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
auto a() post(r: [] { int j = 0; return j == 0; }()) { return 1; }
```

"variable 'j' cannot be implicitly captured in a lambda with no capture-default specified", from the rebuild of the postcondition after the return type is deduced ("while substituting into a lambda expression here").

## Expected

Valid.
