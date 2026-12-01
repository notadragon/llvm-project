# CLANG-959: a constant named only in a contract is not implicitly captured by a capture-default

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/lambda-contract-only-capture-constant-default.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep (#229978 design-doc row); recorded under notadragon_wg21 DECISIONS.md E242 by M1c-Clang
**Stack PR:** S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
void f() {
  const int n = 5;
  auto l1 = [=] { contract_assert(n > 0); };   // accepted
  auto l2 = [&] { contract_assert(n > 0); };   // accepted
  auto l3 = [=] pre(n > 0) {};                 // accepted
}
```

Also in a function template.  Clang does not capture `n` (it is not
odr-used), so the rule against implicit captures made only for contract
assertions is never reached.

## Expected

[expr.prim.lambda.capture]: an entity potentially referenced in a
potentially-evaluated expression is implicitly captured by every
intervening lambda with a capture-default that does not capture it
explicitly, odr-use or not.  `n` is therefore captured only for the
contract assertion, which P2900 [expr.prim.lambda.closure] makes
ill-formed ("local entity 'n' is used only in contract assertions and must
be captured explicitly").  Without a capture-default nothing is captured
and the lambda is valid (E242 a).

`lambda-contract-only-capture-constant.cpp` and
`lambda-contract-only-capture-constant-template.cpp` used to assert the
capture-default cases as valid; those cases moved to the watch test and the
files keep the no-capture-default cases.
