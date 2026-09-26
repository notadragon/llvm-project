// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s

// Mirror of an open GCC bug (GCC-574 in that fork): in a constructor
// precondition or destructor postcondition, a potentially evaluated
// qualified-id naming a non-static member (C::b) is transformed to a class
// member access and is ill-formed ([expr.prim.id.general]), like the
// unqualified b.  GCC accepts it; Clang rejects it (ruled in DECISIONS.md
// I1).  This pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-ctor-pre-qualified-member.C
// in the gnu_gcc fork, which is xfail.

struct C {
  bool b;
  C(char) pre(C::b);      // expected-error {{cannot access non-static member 'b' in the precondition of a constructor}}
  C(short) pre(&C::b != nullptr); // expected-warning {{always true}}
};

struct E {
  bool b;
  ~E() post(E::b);        // expected-error {{cannot access non-static member 'b' in the postcondition of a destructor}}
};
