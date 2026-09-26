// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-547 in this fork's open-issues/; GCC has it too): the
// implicit (*this) transformation is ill-formed in the initializer of a
// postcondition capture of a constructor (D3098R3 [expr.prim.id.general]), as
// it is in a constructor precondition, but it is accepted.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-cdtor-capture-implicit-this-ctor.C

struct A1 {
  int v = 0;
  A1() post [c = v] (c == 0) {} // expected-error {{cannot access non-static member 'v'}}
};
