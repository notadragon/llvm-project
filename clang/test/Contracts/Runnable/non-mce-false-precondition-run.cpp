// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -o %t.observe
// RUN: %t.observe | FileCheck %s --check-prefix=OBSERVE
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe -O2 %libcxx_flags -o %t.observe2
// RUN: %t.observe2 | FileCheck %s --check-prefix=OBSERVE
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=enforce %libcxx_flags -o %t.enforce
// RUN: not --crash %t.enforce | FileCheck %s --check-prefix=ENFORCE
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=enforce -O2 %libcxx_flags -o %t.enforce2
// RUN: not --crash %t.enforce2 | FileCheck %s --check-prefix=ENFORCE
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=quick_enforce %libcxx_flags -o %t.quick
// RUN: not --crash %t.quick
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=quick_enforce -O2 %libcxx_flags -o %t.quick2
// RUN: not --crash %t.quick2

// A precondition that is false for a constant argument, on a constexpr
// function whose evaluation otherwise completes as a constant, is checked at
// run time when the call is not manifestly constant-evaluated: an automatic,
// non-const local initialized by the call, a returned call, and a call
// reached through a constexpr function that is called at run time.  The
// violations are reported once each; enforce aborts at the first and
// quick_enforce traps.
// The compile-time half, with no diagnostic, is
// ../non-mce-false-precondition.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/basic.contract.eval.p17-SMF2.C
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/callerside-checks/ctor.C

#include <contracts>
#include <cstdio>

static int reports;

void handle_contract_violation(const std::contracts::contract_violation &v) {
  ++reports;
  std::printf("violation: %s\n", v.comment());
  std::fflush(stdout);
}

constexpr int c(int x) pre(x > 5) { return x; }
constexpr int h() { return c(1); }

constexpr int f(int x) pre(x > 0) { return x; }

[[gnu::noinline]] int g1() {
  int x = f(0);
  return x;
}

[[gnu::noinline]] int r1() { return f(0); }

int main() {
  std::printf("start reports=%d\n", reports);
  std::fflush(stdout);
  // ENFORCE: start reports=0
  // OBSERVE: start reports=0

  int a = g1();
  // ENFORCE-NEXT: violation: x > 0
  // ENFORCE-NOT: after
  // OBSERVE-NEXT: violation: x > 0
  std::printf("after g1 %d reports=%d\n", a, reports);
  std::fflush(stdout);
  // OBSERVE-NEXT: after g1 0 reports=1

  int r = r1();
  // OBSERVE-NEXT: violation: x > 0
  std::printf("after r1 %d reports=%d\n", r, reports);
  std::fflush(stdout);
  // OBSERVE-NEXT: after r1 0 reports=2

  int b = h();
  // OBSERVE-NEXT: violation: x > 5
  std::printf("after h %d reports=%d\n", b, reports);
  // OBSERVE-NEXT: after h 1 reports=3
}
