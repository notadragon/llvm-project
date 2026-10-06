// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -emit-llvm-only -verify %s
// expected-no-diagnostics

// A lambda in a function template's precondition that captures the
// template's parameter pack, and the same in a contract_assert.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-predicate-lambda-pack-capture.C
// in the gnu_gcc fork, the watch test for GCC's GCC-656 (GCC rejects the
// precondition).

template <class... T>
int g(T... xs) pre([=] { return ((xs > 0) && ...); }()) { return 0; }
template <class... T>
int h(T... xs) { contract_assert([=] { return ((xs > 0) && ...); }()); return 0; }

int a = g(1, 2);
int b = h(1, 2);
