// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fsyntax-only -verify %s
// expected-no-diagnostics

// Mirror of an open GCC bug (GCC-536 in that fork): a destructor's
// postcondition capture initializer runs at entry, while the object is alive,
// so the implicit (*this) transformation is valid there (D3098R3
// [expr.prim.id.general] forbids it only in a destructor's postcondition
// predicate).  GCC rejects it; Clang accepts it, and this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-cdtor-capture-implicit-this-dtor.C

struct A2 {
  int v = 0;
  ~A2() post [c = v] (c == 0) {}
};
