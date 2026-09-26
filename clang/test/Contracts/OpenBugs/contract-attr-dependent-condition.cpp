// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-508 in this fork's open-issues/): the optional condition
// of [[clang::contract_semantic]] and [[clang::contract_message]] is folded
// when the attribute is parsed (checkBoolArg), with no value-dependence
// check, so a template parameter there is "not an integer constant".
//
// No GCC mirror: GCC has no counterpart attributes.

template <bool B> void f(int x) pre [[clang::contract_semantic("observe", B)]] (x > 0) {}
template <bool B> void g(int x) { contract_assert [[clang::contract_message("m", B)]] (x > 0); }
void use() {
  f<true>(1);
  g<false>(1);
}
