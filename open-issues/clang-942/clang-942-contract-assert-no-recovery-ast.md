# CLANG-942: a predicate parse error under `-fno-recovery-ast` crashes

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/contract-assert-no-recovery-ast.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-22; the case comes from EricWF's efcs `contracts-review-20261009` branch (`predicate-error-recovery.cpp`)
**Stack PR:** S1 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
void f(int x) { contract_assert(x > ); }   // -cc1 -fno-recovery-ast
```

"expected expression", then the assertion `E && "no condition"` in `ContractStmt::setCondition`.

## Expected

The parse error alone.
