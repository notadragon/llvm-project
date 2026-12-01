# CLANG-951: `contract_assert` is not a keyword in C++26 without -fcontracts, nor before C++11 with it

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/contract-assert-keyword-cxx26-no-contracts.cpp`, `clang/test/Contracts/OpenBugs/contract-assert-keyword-cxx98-fcontracts.cpp`
**Found by:** owed by notadragon_wg21 DECISIONS.md E227.8 (cor3ntin vs AaronBallman on #221139 / #229978)
**Stack PR:** S1 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
int contract_assert = 1;
```

Accepted by cc1 `-std=c++26` without `-fcontracts`, by the driver with `-std=c++26 -fno-contracts`, and by cc1 `-std=c++98 -fcontracts` (C++11 through C++23 with `-fcontracts`, and C++26 with contracts on, reject it).  Today `contract_assert` is a keyword iff contracts are enabled and the mode is C++11 or later.

## Expected

A reserved keyword in C++26 and later in every case, and in any language mode with `-fcontracts` (E227.8).  `clang/test/Contracts/contract-assert-cxx98.cpp` pins the C++98 identifier behaviour and must flip with the fix; `-fno-contracts` in C++26 then needs a "contracts support is disabled"-style diagnostic for a use (Chuanqi's `cxx26-contracts-keyword.cpp`).
