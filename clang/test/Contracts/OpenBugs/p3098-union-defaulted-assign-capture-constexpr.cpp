// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=enforce -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-963 in this fork's open-issues/).  A union's copy assignment
// defaulted on a later declaration has its contracts checked in constant
// evaluation (union-defaulted-assign-contract-constexpr.cpp, CLANG-930), but
// the tree evaluator's union-copy path does not bind the P3098
// postcondition captures, so a postcondition naming one is not evaluated as
// written.  The first call satisfies the postcondition and must be a
// constant; the second violates it and must be diagnosed.  When both hold,
// this XFAIL becomes an XPASS, the signal to close the bug.

union U {
  int i;
  float f;
  constexpr U(int i) : i(i) {}
  constexpr U &operator=(const U &o) post [old = o.i] (r : r.i == old);
};
constexpr U &U::operator=(const U &) = default;

union V {
  int i;
  float f;
  constexpr V(int i) : i(i) {}
  constexpr V &operator=(const V &o) post [old = o.i] (r : r.i == old + 1); // #vassign
};
constexpr V &V::operator=(const V &) = default;

constexpr int assign(int v) {
  U a(1), b(v);
  a = b;
  return a.i;
}
constexpr int assign_v(int v) {
  V a(1), b(v);
  a = b;
  return a.i;
}
constexpr int ok = assign(2);
static_assert(ok == 2);
constexpr int bad = assign_v(2); // expected-error {{constexpr variable 'bad' must be initialized by a constant expression}}
// expected-error@#vassign {{contract failed}}
