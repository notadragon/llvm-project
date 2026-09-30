// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// Open bug CLANG-614: under observe, each contract problem is warned about
// once, however many times the implementation evaluates the expression.
// Clang warns twice for a static_assert (and for a constexpr variable whose
// evaluation fails, when it re-evaluates to explain why).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/constexpr-contract-observe-warning-once.C,
// an expected pass there.

constexpr int f(const int &v)
  pre(false) // expected-warning {{contract failed}}
{
  return 1;
}

static_assert(f(1) == 1);
