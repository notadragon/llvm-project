// RUN: %clang_cc1 -std=c++26 -fcontracts -Wno-vla-cxx-extension -fsyntax-only -verify %s

// Mirror of an open GCC bug (GCC-495 in that fork, stock GCC too): a VLA
// named only in a contract_assert inside a default-capturing lambda crashes
// GCC.  Clang diagnoses the implicit capture that only a contract assertion
// would cause, as it does for any other local entity, and this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-assert-vla-implicit-capture.C

void v(int n) {
  int a[n];
  auto l = [&] { // expected-error {{local entity 'a' is used only in contract assertions and must be captured explicitly}}
    contract_assert(a[0] == 0); // expected-note {{capture of local entity 'a' is required here}} \
                                // expected-note {{within contract context introduced here}}
  };
  // expected-note@-4 {{add 'a' to the capture list}}
  l();
}
