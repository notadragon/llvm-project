// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3097 -ast-print %s | FileCheck %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3097 -ast-print %s > %t.cpp
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3097 -fsyntax-only %t.cpp
// XFAIL: *

// OPEN BUG (CLANG-526 in this fork's open-issues/): DeclPrinter::VisitFunctionDecl
// prints the function contract specifiers right after the trailing
// requires-clause, before the virt-specifiers, so
// `int f(int x) const override final pre(x > 0)' prints as
// `int f(int x) const pre(x > 0) override final', which does not parse back
// ("'override' must appear before the function contract specifiers").  The
// contract_assert layout shape is ast-print-contract-assert-layout.cpp.
//
// No GCC mirror: -ast-print has no GCC counterpart.

struct B { virtual int f(int x) const pre(x > 0) = 0; };
struct D : B {
  int f(int x) const override final pre(x > 0);
};

// CHECK: int f(int x) const override final pre(x > 0);
