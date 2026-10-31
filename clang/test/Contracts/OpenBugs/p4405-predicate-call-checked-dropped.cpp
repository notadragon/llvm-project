// RUN: not %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -fcontract-evaluation-semantic=enforce -fcontract-analysis-semantic=prove -triple x86_64-unknown-linux-gnu -O2 -emit-llvm-only %s 2>&1 | FileCheck %s
// REQUIRES: x86-registered-target
// XFAIL: *

// OPEN BUG (CLANG-880 in this fork's open-issues/).
//
// In a predicate checked at run time, the analysis evaluation of a call's
// precondition is lost at -O1/-O2: -fcontracts-prove-assume's assumption
// region for the assertion's own analysis evaluation emits the predicate
// first, and the evaluation met at the call there is dropped (as one in a
// predicate) after being entered in the set of evaluations already
// diagnosed, so the evaluation at the same call in the check is never
// made.  `g(0)` is always false (folding); -O0 reports it, and so does
// -fno-contracts-prove-assume.  When it is fixed the XFAIL becomes an
// XPASS, which lit reports.

int g(int x) pre(x != 0);
int g(int x) { return 10 / x; }
int f7(int y) {
  contract_assert(g(0) != 7);
  return y;
}

// CHECK: :[[@LINE-4]]:19: error: contract predicate is always false
