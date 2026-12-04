// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s

// Constant evaluation of contract assertions is not yet implemented, so a call
// to a function with contract assertions, or a contract_assert, is not a
// constant expression rather than evaluated without them.

constexpr int f(int x) pre(x > 0) { return x; }
static_assert(f(1) == 1); // expected-error {{static assertion expression is not an integral constant expression}} \
                          // expected-note {{evaluation of a contract assertion in a constant expression is not yet implemented}}

constexpr int g(int x) {
  contract_assert(x > 0); // expected-note {{evaluation of a contract assertion in a constant expression is not yet implemented}}
  return x;
}
static_assert(g(1) == 1); // expected-error {{static assertion expression is not an integral constant expression}} \
                          // expected-note {{in call to 'g(1)'}}

template <class T>
constexpr T t(T x) pre(x > 0) { return x; }
static_assert(t(1) == 1); // expected-error {{static assertion expression is not an integral constant expression}} \
                          // expected-note {{evaluation of a contract assertion in a constant expression is not yet implemented}}

// Where a constant expression is not required, the initialization is simply
// not constant.
int v = f(1);
