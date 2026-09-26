// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-511 in this fork's open-issues/): nothing here is
// manifestly constant-evaluated, but ShouldDiagnoseUnusedDecl's speculative
// VD->evaluateValue() on the unused `n' runs the lambda's precondition, and
// under observe ExprConstant reports "contract failed during execution of
// constexpr function".  Using `n' (or enforce) makes it go away.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-observe-warning-unused-var-eval.C,
// an expected pass.

struct N { bool r = [](int x) pre(x > 5) { return true; }(1); };

void use() {
  N n;
}
