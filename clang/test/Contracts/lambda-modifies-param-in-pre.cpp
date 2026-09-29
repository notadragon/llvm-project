// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s

// A by-reference lambda capture in a predicate names the captured entity, so
// it is const there ([expr.prim.id.unqual]): the lambda cannot modify a
// parameter, in a free function's contract as in a member function's or in a
// contract_assert.  (The result name is rejected too, with a less specific
// diagnostic: OpenBugs/late-parse-result-name-lambda-diag.cpp, CLANG-610.)
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/lambda-modifies-param-in-pre.C

void f(int i) pre([&] { return ++i > 0; }()) {}                 // expected-error {{inside a contract}}

void f2(int i) { contract_assert([&] { return ++i > 0; }()); }  // expected-error {{inside a contract}}

struct S { void m(int i) pre([&] { return ++i > 0; }()); };      // expected-error {{inside a contract}}
