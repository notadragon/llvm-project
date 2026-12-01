# CLANG-938: an attribute list before `contract_assert` is rejected

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/likely-attribute-before-contract-assert.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-18; the case comes from EricWF's efcs `contracts-review-20261009` branch (`contract-attributes.cpp`)
**Stack PR:** S1 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
void f(int x) { [[likely]] contract_assert(x > 0); }
```

"an attribute list cannot appear here".

## Expected

Valid: an assertion statement is a statement, and an attribute-specifier-seq may precede any statement ([stmt.pre]).
