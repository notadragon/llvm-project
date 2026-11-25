// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -emit-llvm -o /dev/null -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=quick_enforce -emit-llvm -o /dev/null -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -emit-llvm -o /dev/null -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -O2 -emit-llvm -o /dev/null -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=quick_enforce -O2 -emit-llvm -o /dev/null -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -O2 -emit-llvm -o /dev/null -verify %s
// expected-no-diagnostics

// A precondition that is false for a constant argument, on a constexpr
// function whose evaluation otherwise completes as a constant, in calls that
// are not manifestly constant-evaluated.  [basic.contract.eval] makes a
// violation ill-formed only in a manifestly constant-evaluated context, so
// these are well-formed and nothing is diagnosed under enforce, quick_enforce
// or observe; a call that is reached is checked at run time
// (Runnable/non-mce-false-precondition-run.cpp).
//
// The shapes are GCC-1012's, where GCC rejected both under a terminating
// semantic and warned under observe.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/basic.contract.eval.p17-SMF2.C
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/callerside-checks/ctor.C

// h is never called, so c(1) is never evaluated at all.
constexpr int c(int x) pre(x > 5) { return x; }
constexpr int h() { return c(1); }

// An automatic, non-const local initialized by the call.  The same call as a
// returned expression, which draws a warning under observe, is
// OpenBugs/non-mce-observe-fold-warning.cpp (CLANG-920).
constexpr int f(int x) pre(x > 0) { return x; }

int g1() {
  int x = f(0);
  return x;
}
