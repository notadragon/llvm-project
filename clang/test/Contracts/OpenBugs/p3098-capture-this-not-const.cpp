// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=enforce -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-641 in this fork's open-issues/).
//
// A postcondition capture's initializer is in the contract assertion, so
// `this` there is a pointer to const like anywhere else in it, and the
// capture initialized from it is a pointer to const: P3098 keeps the
// constification of outside entities in a capture's initializer, and only
// exempts the capture itself.  Clang deduces `S *` and accepts the
// modification.  When it is diagnosed, the XFAIL becomes an XPASS.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/lambda-this-modifies-object.C
// in the gnu_gcc fork (its `u`), which passes.

struct S {
  int m;
  void t() post [p = this] (p != nullptr); // ok
  void u() post [p = this] (++p->m > 0); // expected-error {{cannot assign to}}
};
