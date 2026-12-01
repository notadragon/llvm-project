# CLANG-940: a contract on a naked function is not diagnosed and crashes CodeGen

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/naked-function-contract.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-20; the case comes from EricWF's efcs `contracts-review-20261009` branch (`contract-on-naked-function.cpp`)
**Stack PR:** S2 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
__attribute__((naked)) void f(int x) pre(x > 0) { __asm__("ret"); }
```

No diagnostic; CodeGen hits UNREACHABLE "DeclRefExpr for Decl not entered in LocalDeclMap?" (`CGExpr.cpp`).

## Expected

Diagnosed: a naked function has no prologue in which to evaluate a contract assertion, and its parameters cannot be named.
