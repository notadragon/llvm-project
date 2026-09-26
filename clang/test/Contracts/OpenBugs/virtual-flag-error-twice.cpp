// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-510 in this fork's open-issues/): for a member of a class
// template that is virtual at its definition, Sema::CheckFunctionContracts
// issues "contracts on virtual functions require '-fcontracts-p3097'" for the
// pattern and again for the instantiation.  One error is expected; -verify
// counts the duplicate as unexpected.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-virtual-flag-error-twice.C,
// an expected pass.

struct B { virtual void f(int) = 0; };
template <class T> struct S : B {
  T m = 0;
  void f(int x) override pre(x > m) {} // expected-error {{contracts on virtual functions require '-fcontracts-p3097'}}
};
void use() {
  S<int> s;
  s.f(1);
}
