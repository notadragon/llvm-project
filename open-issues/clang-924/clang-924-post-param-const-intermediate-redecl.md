# CLANG-924: the const-parameter rule is not checked through an intermediate redeclaration

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/post-param-const-intermediate-redecl.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-4; the case comes from Chuanqi Xu's `contracts_take2` branch (`cxx26-contracts-post-const-param.cpp`, `Modules/contracts-post-const-redecl.cppm`)
**Stack PR:** S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
int f(const int v) post(v > 0);
int f(const int m);
int f(int w);
```

Accepted.  The same third declaration directly after the first is diagnosed, and a definition `int f(int w) { ... }` is diagnosed wherever it is; only a non-defining redeclaration after an intermediate one that keeps the `const` is missed (it seems only the immediately preceding declaration is compared).

## Expected

Error on the third declaration: a parameter odr-used in a postcondition must be const on every declaration ([dcl.contract.func], the note says even on those without the postcondition).
