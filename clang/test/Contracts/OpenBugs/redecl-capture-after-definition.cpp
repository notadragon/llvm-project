// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-42 in this fork's open-issues/; GCC has this shape too):
// repeating a capture-bearing postcondition on a redeclaration is valid
// (P3098: the captures and the predicate satisfy the one-definition rule,
// allowing for renamed parameters), but every repetition is rejected with
// "function redeclaration differs in contract specifier sequence".  These
// are the init-capture, definition-first, and renamed-parameter shapes;
// redecl-capturing-postcondition.cpp has the simple-capture one.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-redecl-capture-after-definition.C

int k(const int x) post [c = x] (c > 0) { return x; }
int k(const int x) post [c = x] (c > 0);

int n(const int x) post [c = x] (c > 0);
int n(const int x) post [c = x] (c > 0);
int n(const int x) post [c = x] (c > 0) { return x; }

int m(const int x) post [c = x] (c > 0);
int m(const int y) post [c = y] (c > 0) { return y; }
