// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -emit-llvm-only -verify %s
// expected-no-diagnostics

// A variable declared in a GNU statement expression in a generic lambda's
// precondition or postcondition.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-stmt-expr-local-generic-lambda.C
// in the gnu_gcc fork, the watch test for GCC's GCC-652 (GCC rejects these
// when the operator() is instantiated).

int k() {
  auto m = [](auto x) pre(({ int y = x; y > 0; })) { return x; };
  return m(1);
}

int k2() {
  auto m = [](auto x) post(r: ({ int z = r; z > 0; })) { return x; };
  return m(1);
}
