// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-38 in this fork's open-issues/): a const function-pointer
// parameter satisfies the postcondition parameter rule (declared const, not
// of array or function type), but it is rejected with "cannot have a function
// type": the check tests isFunctionPointerType() on the written type.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-postcondition-const-function-pointer-param.C,
// which passes -- GCC accepts it.

void f(int (*const g)()) post(g != nullptr) {}
