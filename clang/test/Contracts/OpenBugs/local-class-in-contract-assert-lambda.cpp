// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-554 in this fork's open-issues/; GCC diagnoses it): a
// member function of a local class inside a lambda in a contract_assert
// names the enclosing function's parameter.  That is ill-formed; Clang
// fails an assertion in ScopeWalker::doIt instead of diagnosing it.  The
// precondition shape is local-class-in-predicate-lambda.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-local-class-in-predicate-lambda.C

void f3(int x) {
  contract_assert([&] { struct Q { int m() { return x; } }; return true; }()); // expected-error {{reference to local variable 'x' declared in enclosing function}}
}
