// RUN: not %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -fcontract-evaluation-semantic=enforce -fcontract-analysis-semantic=prove -triple x86_64-unknown-linux-gnu -O2 -emit-llvm-only %s 2>&1 | FileCheck %s
// RUN: not %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -fcontract-evaluation-semantic=observe -fcontract-analysis-semantic=prove -triple x86_64-unknown-linux-gnu -O1 -emit-llvm-only %s 2>&1 | FileCheck %s
// REQUIRES: x86-registered-target
// XFAIL: *

// OPEN BUG (CLANG-879 in this fork's open-issues/).
//
// A caller-side precondition whose predicate calls a function with a
// precondition, at -O1/-O2 under enforce or observe with analysis prove:
// -fcontracts-prove-assume's assumption region for f's precondition in
// `caller` holds the assumption region of the evaluation at the call of g
// in f's check, nested in it, and deleting both regions (neither proven
// soundly) leaves foldPlaceholders merging a deleted block: an assertion
// ("cannot get terminator of non-well-formed block") or a crash.  When it
// is fixed the XFAIL becomes an XPASS, which lit reports.

int g(int x) pre(x != 0);
int g(int x) { return 10 / x; }
int f(int y) pre(g(y) > 0) { return y; }
int caller(int y) { return f(y); }

// CHECK: error: contract assertion cannot be proven
