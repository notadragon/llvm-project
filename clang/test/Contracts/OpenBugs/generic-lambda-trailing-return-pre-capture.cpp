// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -emit-llvm-only %s
// XFAIL: *

// OPEN BUG (CLANG-627).  A generic lambda with a trailing return type whose
// precondition names one of its captures fails an assertion in Sema
// ("cast<CapturingScopeInfo>"); without the trailing return type it compiles
// (../generic-lambda-pre-capture.cpp).  When this compiles, the XFAIL becomes
// an XPASS, which lit reports, and that is the signal to close the bug.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-generic-lambda-trailing-return-pre-capture.C,
// which GCC also fails (an ICE of its own, GCC-633 there).

int f() {
  int t = 1;
  auto l = [t](auto u) -> int pre(u > t) { return u + t; };
  return l(2);
}
