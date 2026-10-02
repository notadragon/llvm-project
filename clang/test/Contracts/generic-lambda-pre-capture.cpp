// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -emit-llvm-only -verify %s
// expected-no-diagnostics

// A generic lambda whose precondition names one of its captures.  GCC ICEs
// on it: this is the mirror of its watch test
// gcc/testsuite/g++.dg/contracts/cpp26/open-bug-generic-lambda-pre-capture.C.
// (With a trailing return type Clang asserts:
// OpenBugs/generic-lambda-trailing-return-pre-capture.cpp.)

int f() {
  int t = 1;
  auto l1 = [t](auto u) pre(u > t) { return u + t; };
  auto l2 = [=](auto u) pre(u > t) { return u + t; };
  return l1(2) + l2(2);
}
