# CLANG-928: a predicate leaking an allocation is not treated as a contract violation

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/constexpr-predicate-leak-observe.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-8; the case comes from EricWF's efcs `contracts-review-20261009` branch (`constexpr-predicate-not-constant.cpp`)
**Stack PR:** S4 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
constexpr int g(int x) pre(*new int(x) == x) { return x; }
constexpr int b = g(1);   // -fcontract-evaluation-semantic=observe
```

"allocation performed here was not deallocated": `b` is not a constant expression, with no contract warning.

## Expected

A predicate that is not a core constant expression is a contract violation in constant evaluation: under observe a warning, and `b` is a constant (notadragon_wg21 DECISIONS.md E8/E225's model).  Arguable on the standard text (the leak is detected at the end of the full evaluation, not of the predicate).
