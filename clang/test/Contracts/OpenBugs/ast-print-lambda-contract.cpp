// RUN: %clang_cc1 -std=c++26 -fcontracts -ast-print %s | FileCheck %s
// XFAIL: *

// WATCH (CLANG-947 in this fork's open-issues/).  -ast-print drops the
// function contract specifiers of a lambda.  When they are printed, this
// XFAIL becomes an XPASS, the signal to close the bug.

auto l = [](int v) pre(v > 0) post(r : r > 0) { return v; };

// CHECK: [](int v) pre(v > 0) post(r : r > 0) {
