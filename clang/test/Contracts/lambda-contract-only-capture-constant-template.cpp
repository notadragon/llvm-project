// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -fsyntax-only -verify -verify-ignore-unexpected=note %s

// A constant odr-used only in a contract assertion of a lambda in a template
// is captured only for the contract assertion, which P2900
// [expr.prim.lambda.closure] makes ill-formed; one only read is not
// captured at all.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-only-capture-constant-template.C
// in the gnu_gcc fork, the watch test for GCC's GCC-653 (GCC does not
// diagnose the odr-use there).

bool nonnull(const int *p) { return p; }

template <class T>
void g() {
  const int n = 5;
  auto l1 = [=] { contract_assert(n > 0); };          // OK
  auto l2 = [=] { contract_assert(nonnull(&n)); };    // expected-error {{local entity 'n' is used only in contract assertions and must be captured explicitly}}
  l1(); l2();
}
template void g<int>();
