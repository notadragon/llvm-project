# CLANG-937: `[[clang::nomerge]]` on an assertion statement crashes

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/nomerge-attribute-contract-assert.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-17; the case comes from EricWF's efcs `contracts-review-20261009` branch (`contract-attributes.cpp`)
**Stack PR:** S2 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
void f(int x) { contract_assert [[clang::nomerge]] (x > 0); }
```

UNREACHABLE in `StmtVisitor` (`StmtVisitor.h:108`), from `CallExprFinder` in `SemaStmtAttr.cpp` walking the `ContractStmt` (`ProcessStmtAttributes` <- `ActOnContractAssert`).

## Expected

No crash: warn and ignore (Eric's test expects a warning), or honour it.
