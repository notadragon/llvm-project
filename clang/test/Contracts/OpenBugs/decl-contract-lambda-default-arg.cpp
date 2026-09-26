// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// expected-no-diagnostics

// Expected pass, mirroring GCC's open bug (GCC-543 in that fork's
// bug-reports/): a lambda in the contract of a function declaration (not a
// definition), in a class or at namespace scope, followed by a declaration
// with a default argument.  Valid code; GCC crashes on the default argument.
// Clang accepts it.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-decl-contract-lambda-default-arg.C
// and open-bug-decl-contract-lambda-default-arg-nsscope.C

struct S {
  void f0(int x) pre([] { return true; }());
};

void f1(int x) pre([x] { return x > 0; }());

void f4(int y = 1);
