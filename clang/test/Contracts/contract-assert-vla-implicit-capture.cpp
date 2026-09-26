// RUN: %clang_cc1 -std=c++26 -fcontracts -Wno-vla-cxx-extension -fsyntax-only -verify %s

// A VLA named only in a contract_assert inside a default-capturing lambda
// is captured only by the contract assertion: diagnosed, as for any other
// local entity.
//
// GCC: gcc/testsuite/g++.dg/contracts/cpp26/contract-assert-vla-implicit-capture.C

void v(int n) {
  int a[n];
  auto l = [&] { // expected-error {{local entity 'a' is used only in contract assertions and must be captured explicitly}}
    contract_assert(a[0] == 0); // expected-note {{capture of local entity 'a' is required here}} \
                                // expected-note {{within contract context introduced here}}
  };
  // expected-note@-4 {{add 'a' to the capture list}}
  l();
}
