// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// Open bug CLANG-613: an array bound whose only non-constant part is a
// contract predicate is a constant bound, so the violation is diagnosed and
// the array is not a VLA.  Clang treats the failed evaluation as a
// non-constant bound and makes a VLA, with only the VLA-extension warning.
// A bound that is not constant apart from its predicate is a VLA, and its
// predicate is left to run time.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/constexpr-contract-array-bound.C,
// an expected pass there.

bool rt();

constexpr int f(const int &v)
  pre(false) // expected-error {{contract failed}}
{
  return 1;
}

int use(int p) {
  char a[f(p)];
  return sizeof a;
}

constexpr int h(const int &v) pre(false) { return rt() ? 1 : 1; }

int use_vla(int p) {
  char a[h(p)]; // expected-warning {{variable length arrays in C++ are a Clang extension}}
  return sizeof a;
}
