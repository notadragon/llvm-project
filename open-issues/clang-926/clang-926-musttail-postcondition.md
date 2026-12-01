# CLANG-926: `[[clang::musttail]]` is accepted in a function with a postcondition

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/musttail-postcondition.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-6; the case comes from EricWF's CodeGen review (#229978 r4286418666) and EricWF's efcs `contracts-review-20261009` branch (`musttail.cpp`)
**Stack PR:** S3/S5 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
int g(int);
int f(int x) post(r : r > 0) { [[clang::musttail]] return g(x); }
```

Accepted; the postcondition is emitted as dead code after the `musttail` call.

## Expected

Rejected: the call is not in tail position, since the postcondition is evaluated after it (GCC: "cannot tail-call: unhandled code after call").  A precondition is no obstacle.
