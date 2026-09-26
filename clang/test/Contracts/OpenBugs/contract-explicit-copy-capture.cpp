// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// expected-no-diagnostics

// Mirror of an open GCC bug (GCC-606 in that fork, which reproduces on stock
// GCC too): in a contract predicate an entity declared outside it is named
// with const type, but a by-copy capture of it is a closure member of the
// entity's own type, so it can be modified in a mutable lambda
// ([expr.prim.id.unqual] example).  GCC gives an explicit capture the
// const-ified type and rejects every ++ below.  Clang gets these right; this
// pins that.  The result-binding shape (`post(r: [r]() mutable { return ++r;
// }() > 0)`) is left out: Clang rejects it for another reason, covered by
// result-binding-lambda-explicit-capture.cpp (CLANG-506 in this fork).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-explicit-copy-capture.C,
// which is XFAIL.

void a1() {
  int v = 1;
  contract_assert([v]() mutable { return ++v; }() > 0);
}

int h1(int x) pre([x]() mutable { return ++x; }() > 0) { return x; }

template <class T>
T t1(T x) pre([x]() mutable { return ++x; }() > 0) { return x; }

int u = t1(1);
