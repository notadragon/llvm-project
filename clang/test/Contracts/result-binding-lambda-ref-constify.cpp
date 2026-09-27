// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s

// The result binding is const in a postcondition's predicate, including
// through a by-reference capture of a lambda there ([expr.prim.id.unqual]).
// In a free function's postcondition the by-reference capture is not
// constified; that is CLANG-41, which the parameter shares.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/result-binding-lambda-ref-constify.C

struct S {
  int b2() post(r: [&] { return ++r; }() > 0) { return 1; } // expected-error {{read-only variable is not assignable}}
  int b3() post(r: [&r] { return ++r; }() > 0) { return 1; } // expected-error {{read-only variable is not assignable}}
};
