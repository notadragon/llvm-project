# CLANG-929: a contract violation in a speculative evaluation is reported

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/constexpr-diagnose-if-speculative.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-9; the case comes from EricWF's efcs `contracts-review-20261009` branch (`constexpr-not-manifestly-constant-evaluated.cpp`)
**Stack PR:** S4 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
constexpr int f(int x) pre(x > 0) { return x; }
void d(int x) __attribute__((diagnose_if(f(x), "", "warning")));
void g() { d(0); }
```

"contract failed during execution of constexpr function": an error under enforce, a warning under observe.  Likewise for an `enable_if` condition.

## Expected

The condition of `diagnose_if` / `enable_if` is evaluated speculatively; a failed evaluation means the attribute does not apply, and nothing is reported.  An extension, low priority.
