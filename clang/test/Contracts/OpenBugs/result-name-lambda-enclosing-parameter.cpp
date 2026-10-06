// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-635).  A lambda's postcondition result name with the name of a
// parameter of the enclosing function is rejected ("declaration of result
// name 'x' shadows parameter").  [basic.scope.contract]/2 makes a result name
// conflict only with the parameters of the function the postcondition
// belongs to -- here the lambda's call operator -- and, on a lambda, with its
// init-captures.  When this compiles, the XFAIL becomes an XPASS, which lit
// reports, and that is the signal to close the bug.  (Found from the EDG M16b
// shapes.)
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/result-name-lambda-enclosing-scope.C,
// which passes.

// expected-no-diagnostics

int p(int x) {
  auto l = [](int y) post(x : x > 0) { return y; };
  return l(1);
}

struct S {
  int m(int x) {
    auto l = [](int y) post(x : x > 0) { return y; };
    return l(1);
  }
};
