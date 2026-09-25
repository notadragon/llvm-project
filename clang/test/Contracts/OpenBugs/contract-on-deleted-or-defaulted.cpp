// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-36 in this fork's open-issues/): [dcl.contract.func] says a
// deleted function, and a function defaulted on its first declaration, shall
// not have a function-contract-specifier-seq.  Both are accepted silently.
// (The paragraph's virtual-function case is lifted by P3097, which this
// branch implements, so it is not tested here.)
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-on-deleted-or-defaulted.C,
// which passes -- GCC diagnoses both.

void del(int x) pre(x > 0) = delete; // expected-error {{deleted}}

struct S {
  S() pre(true) = default;           // expected-error {{defaulted}}
};

// Control: defaulted on a later declaration; the contract is on the first.
struct T {
  T() pre(true);
};
T::T() = default;
