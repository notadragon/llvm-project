// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -emit-llvm -o /dev/null -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -O2 -emit-llvm -o /dev/null -verify %s
// XFAIL: *

// WATCH (CLANG-920 in this fork's open-issues/).  Under observe, a precondition
// that is false for a constant argument, met while code generation folds a
// call that is not manifestly constant-evaluated, is reported as "contract
// failed during execution of constexpr function": the fold completes (an
// observed violation does not stop it), and ContractProblemReport reports the
// problems of any completed evaluation, whether or not it is in a constant
// context.  Nothing here is manifestly constant-evaluated, so
// [basic.contract.eval] gives the violations no compile-time effect; the calls
// are checked at run time.  Enforce and quick_enforce are silent (the fold
// fails), as is -fsyntax-only, and `int x = f(0);` is silent under every
// semantic (../non-mce-false-precondition.cpp).  When nothing below is
// diagnosed, this XFAIL becomes an XPASS.

constexpr int f(int x) pre(x > 0) { return x; }
constexpr int h() { return f(0); }

int r1() { return f(0); }
int r2() { return f(0) + 1; }
int r3() {
  int b = h();
  return b;
}
int r4() { return h(); }

// expected-no-diagnostics
