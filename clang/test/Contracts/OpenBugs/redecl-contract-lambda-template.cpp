// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-602 in this fork's open-issues/): a lambda that captures
// a parameter, in the contract of an out-of-line declarator with a
// qualified name, crashes Sema::tryCaptureVariable (assertion `idx < size()`
// indexing FunctionScopes) -- templated or not, and whatever the first
// declaration says.  Every redeclaration below is valid: [dcl.contract.func]
// / [basic.def.odr] make the repeated lambda-expression the same.  Once the
// crash is fixed this still fails on CLANG-603 (redecl-contract-lambda.cpp)
// until that is fixed too.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-redecl-contract-lambda-template.C
// in the gnu_gcc fork (GCC-611, xfail).

// Member of a class template, defined out of line.
template <class T> struct S { int f(int x) pre([&] { return x > 0; }()); };
template <class T> int S<T>::f(int x) pre([&] { return x > 0; }()) { return x; }

// Member function template.
struct A { template <class T> T g(T x) pre([&] { return x > 0; }()); };
template <class T> T A::g(T x) pre([&] { return x > 0; }()) { return x; }

// Non-template member, and a namespace member defined with a qualified name.
struct B { void h(int x) pre([&] { return x > 0; }()); };
void B::h(int x) pre([&] { return x > 0; }()) {}
namespace N { void h(int x) pre([&] { return x > 0; }()); }
void N::h(int x) pre([&] { return x > 0; }()) {}
