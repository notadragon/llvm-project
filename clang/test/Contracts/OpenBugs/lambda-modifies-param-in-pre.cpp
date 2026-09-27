// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-41 in this fork's open-issues/): a parameter named in a
// contract predicate is const there, including through a by-reference
// lambda capture.  In a free function's precondition the lambda can modify
// it: `pre([&]{ return ++i > 0; }())' is accepted, and likewise the result
// name in a free function's postcondition.  The member-function and
// contract_assert forms are rejected (the controls).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-lambda-modifies-param-in-pre.C,
// which passes -- GCC rejects all three.

void f(int i) pre([&] { return ++i > 0; }()) {}                 // expected-error {{inside a contract}}

void f2(int i) { contract_assert([&] { return ++i > 0; }()); }  // expected-error {{inside a contract}}

struct S { void m(int i) pre([&] { return ++i > 0; }()); };      // expected-error {{inside a contract}}

int g() post(r: [&] { return ++r > 0; }()) { return 1; }            // expected-error {{read-only variable is not assignable}}
