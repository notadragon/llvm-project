// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3097 -fsyntax-only -verify %s

// Mirror of an open GCC bug (GCC-523 in that fork): GCC's P3097 interface
// wrapper for a contracted virtual function drops the callee's attributes,
// so discarding the result of a [[nodiscard]] virtual function is not
// diagnosed.  Clang warns, and this pins that.  (The caller-side half of the
// GCC bug has no mirror: Clang has no caller-side checking.)
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-virtual-wrapper-drops-nodiscard.C

struct B { [[nodiscard]] virtual int v(int x) pre(x > 0); };
void u(B &b) { b.v(1); } // expected-warning {{ignoring return value of function declared with 'nodiscard' attribute}}
