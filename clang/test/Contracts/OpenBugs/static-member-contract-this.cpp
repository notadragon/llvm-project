// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-922 in this fork's open-issues/).  A contract assertion of a
// static member function that names a non-static data member, implicitly
// or through 'this', is accepted; there is no 'this' in a static member
// function ([expr.prim.this]), so each is ill-formed.  With a definition and
// a call, CodeGen then asserts ("no 'this' value for this function").  When
// both are rejected, this XFAIL becomes an XPASS, the signal to close the
// bug.

struct S {
  int x;
  static void s1() pre(x > 0);       // expected-error {{}}
  static void s2() pre(this->x > 0); // expected-error {{}}
  static int s3() post(r : r == x) { return 0; } // expected-error {{}}
};
