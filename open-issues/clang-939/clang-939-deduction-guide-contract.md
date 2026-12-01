# CLANG-939: a deduction guide may carry a function contract specifier

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/deduction-guide-contract.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-19; the case comes from EricWF's efcs `contracts-review-20261009` branch (`contract-on-declaration-kind.cpp`)
**Stack PR:** S2 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
template <class T> struct A { A(T); };
A(int) -> A<int> pre(true);
```

Accepted.

## Expected

Ill-formed: a deduction guide is not a function declaration and its grammar has no place for a contract specifier ([temp.deduct.guide]).
