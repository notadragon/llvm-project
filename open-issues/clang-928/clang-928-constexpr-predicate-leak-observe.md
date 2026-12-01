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
constexpr int b = g(1);
```

"allocation performed here was not deallocated": `b` is not a constant expression, with no contract diagnostic, under observe, enforce and quick_enforce alike.

## Expected

A violation (notadragon_wg21 DECISIONS.md E232 a, consistent with E225 and with the EDG front end): the predicate is not a core constant expression, so under observe it warns and the evaluation continues (`b` is a constant), and under enforce and quick_enforce it is an error ("contract failed during execution of constexpr function").  The leaked allocation is discarded with the rest of the predicate's effects (E8).
