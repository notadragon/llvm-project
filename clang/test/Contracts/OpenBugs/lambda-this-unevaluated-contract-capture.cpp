// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-941 in this fork's open-issues/).  An entity a lambda with a
// capture-default captures implicitly only because it is odr-used inside a
// contract assertion must be captured explicitly.  An unevaluated mention of
// 'this' outside the assertion (sizeof(this)) is not an odr-use, so 'this'
// is still captured only for the assertion and the lambda is ill-formed.
// It is accepted; the same with a local variable (sizeof(y)) is diagnosed.
// When it is rejected, this XFAIL becomes an XPASS, the signal to close the
// bug.

struct A {
  int x;
  void h() {
    [&] { // expected-error {{'this' is used only in contract assertions and must be captured explicitly}}
      (void)sizeof(this);
      contract_assert(x > 0);
    }();
  }
};
