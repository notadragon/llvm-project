// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-603 in this fork's open-issues/): a redeclaration that
// repeats, token for token, a contract containing a lambda-expression is
// rejected ("... differs in contract specifier sequence"), template or
// not.  [dcl.contract.func] requires the sequences to be the same, defined
// by [basic.def.odr], under which the repeated lambda-expression is
// equivalent: every redeclaration below is valid.  (The capturing
// out-of-line member shapes crash instead: CLANG-602,
// redecl-contract-lambda-template.cpp.)
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-redecl-contract-lambda-template.C
// in the gnu_gcc fork (GCC-611, xfail; GCC accepts only D::h).

bool g();

// Non-template member, captureless lambda (GCC accepts this one).
struct D { void h(int x) pre([] { return true; }()); };
void D::h(int x) pre([] { return true; }()) {}

// Non-template member, captureless lambda whose call does not fold.
struct C { void h() pre([] { return g(); }()); };
void C::h() pre([] { return g(); }()) {}

// Namespace-scope function, capturing lambda.
void fb(int x) pre([&] { return x > 0; }());
void fb(int x) pre([&] { return x > 0; }()) {}

// Namespace-scope function template, capturing lambda.
template <class T> T fa(T t) pre([&] { return t > 0; }());
template <class T> T fa(T t) pre([&] { return t > 0; }()) { return t; }

// Member of a class template, captureless lambda.
template <class T> struct S { int f(int x) pre([] { return true; }()); };
template <class T> int S<T>::f(int x) pre([] { return true; }()) { return x; }
