# CLANG-936: `[[likely]]` is accepted on a function contract specifier

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/likely-attribute-on-contract-specifier.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-16; the case comes from EricWF's efcs `contracts-review-20261009` branch (`contract-attributes.cpp`)
**Stack PR:** S2 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
void f(int x) pre [[likely]] (x > 0);
```

Accepted silently (also `post [[unlikely]]`).  `pre [[maybe_unused]]` is rejected.

## Expected

Ill-formed: the likelihood attributes apply only to labels and statements ([dcl.attr.likelihood]).
