// RUN: %clang_cc1 -std=c++26 -fsyntax-only -verify -verify-ignore-unexpected=note -Wno-array-bounds %s

// `a[1]` on a one-element array is an indirection through a pointer that
// points to no object, which is undefined ([expr.unary.op]/1), so an empty
// class stored to it, `a[1] = e`, is not a core constant expression even
// though the trivial assignment reads and writes nothing.  Clang rejects it;
// GCC accepts it (stock, gnu_gcc GCC-831, deferred), and its watch test is
// the program below.  Not contracts-specific.  GCC's control, the empty copy
// from it, which GCC rejects, is accepted by Clang: CLANG-779, whose watch
// test is OpenBugs/constexpr-empty-copy-past-end.cpp.  The control here is
// a non-empty class copied from it.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-constexpr-empty-store-past-end.C

struct E {};
constexpr bool f() {
  E a[1];
  E e;
  a[1] = e;
  return true;
}
static_assert(f()); // expected-error {{not an integral constant expression}}

struct S { int x; };
constexpr bool g() { S a[1]{}; S s2 = a[1]; (void)s2; return true; }
static_assert(g()); // expected-error {{not an integral constant expression}}
