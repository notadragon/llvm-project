# CLANG-944: a block naming the result name crashes with `-fblocks`

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/result-name-block-capture.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-24; the case comes from EricWF's efcs `contracts-review-20261009` branch (`result-name-capture.cpp`)
**Stack PR:** S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
int b1() post(r: ^{ return r > 0; }()) { return 1; }   // -fblocks
```

Assertion in `cast<VarDecl>` on the result binding.

## Expected

No crash (Eric's branch rejects it; accepting it would also do).
