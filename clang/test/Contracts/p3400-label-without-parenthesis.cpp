// RUN: %clang_cc1 -std=c++26 -fcontracts -fno-contracts-p4451 -fsyntax-only -verify %s

// A malformed assertion-control label is diagnosed, and parsing recovers, as
// an unparenthesized predicate is (pre-without-parenthesis.cpp).  The label is
// reported as needing -fcontracts-p3400 with P4451, which C++26 implies,
// turned off.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/pre-without-parenthesis.C in
// the gnu_gcc fork.

void j(int x) pre<1 x;            // expected-error {{assertion-control labels require '-fcontracts-p3400'}} expected-error {{expected '>'}}

int after = undeclared;           // expected-error {{use of undeclared identifier 'undeclared'}}
