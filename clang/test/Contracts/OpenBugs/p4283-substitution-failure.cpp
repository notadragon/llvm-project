// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4283 -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-28 in this fork's open-issues/; GCC has it too): a
// contract's requires-clause is "associated constraints" (P4283), so a
// substitution failure in it means "not satisfied" and discards the contract,
// and a false conjunct stops substitution of the next.  Both are hard errors.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-p4283-substitution-failure.C

template <class T>
int f(T t) pre requires(T::value > 0)(t > 0) { return 1; }

template <class T> concept C = sizeof(T) > 100;
template <class T>
int g(T t) pre requires(C<T> && T::value > 0)(t > 0) { return 1; }

int h() { return f(1) + g(1); }
