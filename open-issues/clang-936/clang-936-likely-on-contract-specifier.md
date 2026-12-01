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

Ill-formed: the likelihood attributes apply only to labels and statements ([dcl.attr.likelihood]).  Diagnosed with a warning that the attribute is ignored, in the `-Wignored-attributes` family (notadragon_wg21 DECISIONS.md E236 a), as our GCC and the EDG front end do.  (Clang errors for `[[likely]]` on a declaration, "'likely' attribute cannot be applied to a declaration"; E236 chose a warning here.)
