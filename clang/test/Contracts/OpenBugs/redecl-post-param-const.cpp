// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-543 in this fork's open-issues/): a non-reference parameter
// odr-used in a postcondition must be const on every declaration of the
// function ([dcl.contract.func]; the note says this applies even to
// declarations without the postcondition), but a non-defining redeclaration
// with a non-const parameter is accepted.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-redecl-post-param-const.C

void f(const int x) post(x > 0);
void f(int x);
void f(const int x) {}

// The diagnostic may reasonably point at the redeclaration or at the use in
// the postcondition, and comes with a note, so neither is pinned to a line.
// expected-error@* {{must be declared const}}
// expected-note-re@* 0+ {{{{.*}}}}
