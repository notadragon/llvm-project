// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-42 in this fork's open-issues/): a redeclaration repeating
// a capturing postcondition token for token is rejected with "function
// redeclaration differs in contract specifier sequence".  Under P3098 the
// captures and the predicate are the contract's constituent statements and
// satisfy the one-definition rule, so the two are the same.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-redecl-capturing-postcondition.C,
// which passes -- GCC accepts it.

int f(int x) post [x] (r : r == x + 1);
int f(int x) post [x] (r : r == x + 1) { return x + 1; }
