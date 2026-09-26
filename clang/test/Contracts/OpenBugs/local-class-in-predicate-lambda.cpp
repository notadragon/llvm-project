// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-554 in this fork's open-issues/; GCC diagnoses it): a
// member function of a local class inside a lambda in a precondition names
// the enclosing function's parameter.  That is ill-formed, as it is in a
// function body, but tryCaptureVariable's contract carve-out lets it
// through with no capture; with a call to the member, CodeGen then crashes.
// The contract_assert shape is local-class-in-contract-assert-lambda.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-local-class-in-predicate-lambda.C

void f1(int x) pre([&] { struct Q { int m() { return x; } }; return true; }()); // expected-error {{reference to local variable 'x' declared in enclosing function}}
void f2(int x) pre([&] { struct Q { int m() { return x; } }; return Q{}.m() > 0; }()) {} // expected-error {{reference to local variable 'x' declared in enclosing function}}
