# CLANG-961: `[[deprecated]]` on a result name is applied, not ignored

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/result-name-deprecated-ignored.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep (EricWF's `result-name-warnings.cpp`); recorded under notadragon_wg21 DECISIONS.md E244 by M1c-Clang
**Stack PR:** S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
int g(int x) post(r [[deprecated]] : r > 0) { return x; }
```

"'r' is deprecated" at the use of `r` in the predicate.

## Expected

[dcl.attr.deprecated] lists the entities the attribute may apply to, and a
result name is not a variable (it has no storage of its own).  The
attribute is ignored with a warning ("'deprecated' attribute ignored"), as
Clang treats an inapplicable standard attribute (E244 a).
`result-name-attributes.cpp` asserts today's behaviour and must flip with
the fix.
