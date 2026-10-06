// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=enforce -Wall -Wextra -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-633).  A parameter named in a precondition's predicate,
// or in a P3098 capture's initializer, is used there, so assigning it in the
// body does not make it "set but not used"; Clang warns
// -Wunused-but-set-parameter for both.  When it stops, the XFAIL becomes an
// XPASS.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/param-set-used-in-contract.C,
// which passes.

int f(int i) pre (i > 0) { i = 2; return 0; }
int g(int i) post [j = i] (r: r != j) { i = 2; return 0; }
