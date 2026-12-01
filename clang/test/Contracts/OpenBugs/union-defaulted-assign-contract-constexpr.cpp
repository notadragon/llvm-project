// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-930 in this fork's open-issues/).  The contracts of a member
// of a union that is defaulted on a later declaration are not evaluated: the
// defaulted copy assignment (and copy constructor) of a union is applied as
// a copy of the object representation, without the call that would evaluate
// the precondition.  In constant evaluation the violated precondition is
// not seen; union-defaulted-copy-contract-run.cpp shows the same at run
// time.  When the violation is diagnosed, this XFAIL becomes an
// XPASS, the signal to close the bug.

union U {
  int i;
  float f;
  constexpr U(int i) : i(i) {}
  constexpr U &operator=(const U &o) pre(o.i != 3);
};
constexpr U &U::operator=(const U &) = default;

constexpr int g(int v) {
  U a(1), b(v);
  a = b;
  return a.i;
}
constexpr int ok = g(2);
constexpr int fails = g(3); // expected-error {{constexpr variable 'fails' must be initialized by a constant expression}}
