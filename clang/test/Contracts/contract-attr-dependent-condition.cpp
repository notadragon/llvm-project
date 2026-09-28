// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s

// The optional condition of [[clang::contract_semantic]] and
// [[clang::contract_message]] may depend on a template parameter: it is kept
// and evaluated on instantiation.  (Whether the value takes effect is
// CLANG-607: nothing reads either attribute's condition yet.)
//
// No GCC mirror: GCC has no counterpart attributes.

template <bool B> void f(int x) pre [[clang::contract_semantic("observe", B)]] (x > 0) {}
template <bool B> void g(int x) { contract_assert [[clang::contract_message("m", B)]] (x > 0); }
void use() {
  f<true>(1);
  g<false>(1);
}

template <int N> void h(int x) pre [[clang::contract_semantic("observe", N)]] (x > 0) {}
template <class T> void k(int x) pre [[clang::contract_semantic("observe", T::value)]] (x > 0) {} // #k
struct NotConstant { static int value; }; // #value
void bad() {
  h<2>(1);
  k<NotConstant>(1); // expected-note {{in instantiation of}}
}
// expected-error@#k {{constexpr if condition is not a constant expression}}
// expected-note@#k {{read of non-const variable 'value'}}
// expected-note@#value {{declared here}}
