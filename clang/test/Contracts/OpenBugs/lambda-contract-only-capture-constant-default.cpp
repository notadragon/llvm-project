// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-959 in this fork's open-issues/).  An entity potentially
// referenced in a potentially-evaluated expression is implicitly captured
// by every intervening lambda with a capture-default, odr-use or not
// ([expr.prim.lambda.capture]).  So a constant that a lambda with a
// capture-default names only in a contract assertion is captured only for
// the contract assertion, which P2900 [expr.prim.lambda.closure] makes
// ill-formed (notadragon_wg21 DECISIONS.md E242).  Clang does not capture
// it and accepts.  Without a capture-default nothing is captured and the
// program is valid (lambda-contract-only-capture-constant.cpp).  When these
// are diagnosed, this XFAIL becomes an XPASS, the signal to close the bug.

void f() {
  const int n = 5;
  constexpr int c = 6;
  auto l1 = [=] { contract_assert(n > 0); }; // expected-error {{local entity 'n' is used only in contract assertions and must be captured explicitly}}
  auto l2 = [&] { contract_assert(n > 0); }; // expected-error {{local entity 'n' is used only in contract assertions and must be captured explicitly}}
  auto l3 = [=] { contract_assert(c > 0); }; // expected-error {{local entity 'c' is used only in contract assertions and must be captured explicitly}}
  auto l4 = [=] pre(n > 0) {};               // expected-error {{local entity 'n' is used only in contract assertions and must be captured explicitly}}
  l1(); l2(); l3(); l4();
}

template <class T>
void g() {
  const int n = 5;
  auto l1 = [=] { contract_assert(n > 0); }; // expected-error {{local entity 'n' is used only in contract assertions and must be captured explicitly}}
  auto l2 = [=] pre(n > 0) {};               // expected-error {{local entity 'n' is used only in contract assertions and must be captured explicitly}}
  l1(); l2();
}
template void g<int>();
