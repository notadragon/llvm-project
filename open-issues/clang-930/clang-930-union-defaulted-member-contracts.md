# CLANG-930: contracts of a later-defaulted union copy operation are not evaluated

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/union-defaulted-assign-contract-constexpr.cpp`, `clang/test/Contracts/OpenBugs/union-defaulted-copy-contract-run.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-10; the case comes from EricWF's efcs `contracts-review-20261009` branch (`constexpr-structors-and-lambdas.cpp`, `contracts-defaulted-functions.cpp`, `Runnable/defaulted-functions.cpp`)
**Stack PR:** S4/S5 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
union U {
  int i; float f;
  constexpr U(int i) : i(i) {}
  constexpr U &operator=(const U &o) pre(o.i != 3);
};
constexpr U &U::operator=(const U &) = default;
constexpr int g(int v) { U a(1), b(v); a = b; return a.i; }
constexpr int fails = g(3);
```

Accepted: the defaulted copy assignment of a union is applied as a copy of the object representation without evaluating the precondition.  At run time the copy constructor and copy assignment (defaulted on a later declaration) are a memcpy and none of their contract assertions is evaluated.  The same class as a struct is checked.

## Expected

The contract assertions of a member defaulted on a later declaration are evaluated (constant evaluation: `fails` is not a constant; run time: the checks run).
