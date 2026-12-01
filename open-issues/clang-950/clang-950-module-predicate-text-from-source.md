# CLANG-950: the predicate text of an imported function is re-read from the module's source

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/module-predicate-text-source-deleted.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-30; the case comes from EricWF's efcs `contracts-review-20261009` branch (`Modules/contracts-predicate-text.cppm`)
**Stack PR:** S2/S6 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
// C.cppm: export module C; export inline int g(int x) pre(x > 0) { return x; }
// build C.pcm, delete C.cppm, compile an importer that calls g to code
```

"fatal error: cannot open file 'C.cppm'" and then an assertion in `PresumedLoc::getFilename`.  With the source edited instead, the edited text would be reported.

## Expected

The predicate text is stored in the module file and the importer takes it from there.  (The PCH analogue under `-fno-validate-pch` is a recorded divergence in the test-gap ledger, not a row.)
