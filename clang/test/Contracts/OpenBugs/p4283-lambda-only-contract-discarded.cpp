// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4283 -fcontract-evaluation-semantic=enforce -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-632).  A lambda in a function template whose only
// contract specifier is discarded in an instance (its requires-clause is
// not satisfied) fails an assertion in
// Sema::ActOnFinishContractSpecifierSequence ("Expected at least one
// contract").  The instance has no contract assertion, so l1(-1.5) is a
// constant 1.  When it compiles, the XFAIL becomes an XPASS.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4283-lambda-only-contract-discarded.C,
// which passes.

template <class T> concept Int = __is_same(T, int);

template <class T> constexpr int l1(T t) {
  auto a = [](T x) pre requires Int<T> (x > 0) { return 1; };
  return a(t);
}
static_assert(l1(-1.5) == 1);
static_assert(l1(1) == 1);
