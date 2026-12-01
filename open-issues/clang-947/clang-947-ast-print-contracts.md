# CLANG-947: `-ast-print` misplaces constructor contracts and drops lambda contracts

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/ast-print-ctor-contract-mem-init.cpp`, `clang/test/Contracts/OpenBugs/ast-print-lambda-contract.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-27; the case comes from EricWF's efcs `contracts-review-20261009` branch (`AST/contracts-ast-print.cpp`)
**Stack PR:** S2 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
struct S { int x; S(int y) pre(y > 0) : x(y) {} };
auto l = [](int v) pre(v > 0) { return v; };
```

Prints `S(int y) : x(y) pre(y > 0) {`, which does not parse, and prints the lambda without its contracts.

## Expected

Reparseable output: `S(int y) pre(y > 0) : x(y)`, and the lambda's contract specifiers printed.
