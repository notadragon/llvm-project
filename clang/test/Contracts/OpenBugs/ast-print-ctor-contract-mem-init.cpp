// RUN: %clang_cc1 -std=c++26 -fcontracts -ast-print %s | FileCheck %s
// XFAIL: *

// WATCH (CLANG-947 in this fork's open-issues/).  -ast-print puts a
// constructor's function contract specifiers after its mem-initializer-list
// (`S(int y) : x(y) pre(y > 0)`), which does not parse; they belong after
// the declarator, before the ctor-initializer.  The printed lambda
// contracts are ast-print-lambda-contract.cpp.  When the output is
// reparseable, this XFAIL becomes an XPASS, the signal to close the bug.

struct S {
  int x;
  S(int y) pre(y > 0) : x(y) {}
};

// CHECK: S(int y) pre(y > 0) : x(y) {
