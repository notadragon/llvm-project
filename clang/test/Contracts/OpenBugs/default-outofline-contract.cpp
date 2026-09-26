// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s

// Mirror of an open GCC bug (GCC-526 in that fork): an out-of-line explicitly
// defaulted function whose defaulting declaration repeats the class-scope
// contract (valid) or adds one to a constructor (ill-formed) crashes GCC.
// Clang accepts the first and diagnoses the second, and this pins that.  The
// destructor form, which Clang does not compare, is
// dtor-redecl-contracts-not-compared.cpp.
//
// Mirrors: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-default-outofline-contract.C
// and open-bug-default-outofline-adds-contract.C

struct S {
  int i = 0;
  S &operator=(const S &) pre(i >= 0);
};
S &S::operator=(const S &) pre(i >= 0) = default;

struct T { T(); }; // expected-note {{previously declared without contracts here}}
T::T() pre(true) = default; // expected-error {{method out-of-line definition differs in contract specifier sequence}}
