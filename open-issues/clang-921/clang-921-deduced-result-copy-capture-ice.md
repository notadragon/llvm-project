# CLANG-921: copy-capturing the result name of a deduced-return function crashes

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/result-name-copy-capture-deduced.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-1; the case comes from Chuanqi Xu's `contracts_take2` branch (`cxx26-contracts-nested-lambda-capture.cpp`) and EricWF's efcs `contracts-review-20261009` branch (`result-name-capture.cpp`)
**Stack PR:** S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
auto f() post(r: [=] { return r; }()) { return 1; }
auto g() post(r: [r] { return r > 0; }()) { return 1; }
```

`-fsyntax-only` asserts in `ASTContext::getTypeInfoImpl` ("cannot request the size of an undeduced or dependent auto type"): building the closure's by-copy capture of `r` asks for the size of the not-yet-deduced `auto`.  Also in a function template.  `[&]` and a non-deduced return type are fine.

## Expected

No crash.  Whether the program is accepted (take2 accepts; the postcondition is rebuilt after deduction, notadragon_wg21 DECISIONS.md E228.3) or diagnosed (our GCC: "capture by copy of incomplete type 'auto'") is a user decision; the watch test only asks that it not crash.
