# CLANG-941: an unevaluated `this` hides a contract-only implicit capture

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/lambda-this-unevaluated-contract-capture.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-21; the case comes from EricWF's efcs `contracts-review-20261009` branch (`lambda.cpp`, CaptureThisByRef)
**Stack PR:** S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
struct A { int x; void h() { [&] { (void)sizeof(this); contract_assert(x > 0); }(); } };
```

Accepted (`lambda-contract-diagnostics.cpp`'s CaptureThisByRef namespace exercises the shape without pinning an error).  Without the `sizeof(this)`, and for a local variable with `sizeof(y)`, "... is used only in contract assertions and must be captured explicitly" is given.

## Expected

Ill-formed: `sizeof(this)` is not an odr-use, so `this` is still implicitly captured only for the contract assertion.
