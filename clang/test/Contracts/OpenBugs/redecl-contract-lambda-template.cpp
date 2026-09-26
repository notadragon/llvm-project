// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// OPEN BUG (CLANG-602 in this fork's open-issues/): a lambda that captures
// a parameter, in the contract of an out-of-line declarator with a
// qualified name, crashes Sema::tryCaptureVariable (assertion `idx < size()`
// indexing FunctionScopes) -- templated or not, and whatever the first
// declaration says.  Each redeclaration below is ill-formed, no diagnostic
// required: within one translation unit the two lambda-expressions are not
// the same ([dcl.contract.func]).  Clang's usual rejection ("differs in
// contract specifier sequence") is what is expected in place of the crash.
//
// Mirror: GCC rejects these ("mismatched contract condition"), as it may.

// Member of a class template, defined out of line.
template <class T> struct S { int f(int x) pre([&] { return x > 0; }()); };
template <class T> int S<T>::f(int x) pre([&] { return x > 0; }()) { return x; } // expected-error {{differs in contract specifier sequence}}

// Member function template.
struct A { template <class T> T g(T x) pre([&] { return x > 0; }()); };
template <class T> T A::g(T x) pre([&] { return x > 0; }()) { return x; } // expected-error {{differs in contract specifier sequence}}

// Non-template member, and a namespace member defined with a qualified name.
struct B { void h(int x) pre([&] { return x > 0; }()); };
void B::h(int x) pre([&] { return x > 0; }()) {} // expected-error {{differs in contract specifier sequence}}
namespace N { void h(int x) pre([&] { return x > 0; }()); }
void N::h(int x) pre([&] { return x > 0; }()) {} // expected-error {{differs in contract specifier sequence}}
