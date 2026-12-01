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

Accepted (notadragon_wg21 DECISIONS.md E231 a): the postcondition is rebuilt after return-type deduction (E228.3), so when the copy capture is formed the result name's type is the deduced return type.  Nothing in [dcl.contract.res] or [expr.prim.lambda.capture] forbids the capture; take2 accepts.  The watch test expects all three functions (and a use of each) to be accepted with no diagnostic.
