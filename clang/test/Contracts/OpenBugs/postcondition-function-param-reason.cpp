// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-38 in this fork's open-issues/): the postcondition
// parameter rule's reasons are swapped for functions.  A non-const function
// pointer is told it "cannot have a function type" (it has pointer type; the
// problem is that it is not const), and a parameter declared with function
// type is told it "must be declared const".
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-postcondition-function-param-reason.C,
// which pins GCC's "must be const" for the function-pointer case.

void f2(int (*g)()) post(g != nullptr) {} // expected-error {{parameter 'g' referenced in contract postcondition must be declared const}} expected-note {{declared here}}
void f4(int g()) post(g != nullptr) {}    // expected-error {{parameter 'g' referenced in contract postcondition cannot have a function type}} expected-note {{declared here}}
