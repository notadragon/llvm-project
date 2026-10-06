// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-634).  A lambda's postcondition result name hides an enclosing
// variable of the same name for the rest of the enclosing scope, not just
// inside the postcondition: after the lambda-expression, the name is "use of
// undeclared identifier", including in the lambda's own call arguments and in
// a later lambda capturing it.  A function declared in block scope, or a
// member of a local class, with the same result name does not do it.  When
// this compiles, the XFAIL becomes an XPASS, which lit reports, and that is
// the signal to close the bug.  (Found from the EDG M16b shapes.)
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/result-name-lambda-enclosing-scope.C,
// which passes.

// expected-no-diagnostics

int q() {
  int r = 1;
  auto l = [](int y) post(r : r > 0) { return y; };
  return r + l(1);
}

int q2() {
  int r = 2;
  auto l = [](int y) post(r : r > 0) { return y; };
  auto m = [&] { return r; };
  return m() + l(1);
}

int w = [](int y) {
  int x = y;
  return [x](int z) post(x : x > 0) { return z; }(x);
}(1);

int n = [x = 1] {
  return [](int y) post(x : x > 0) { return y; }(x);
}();
