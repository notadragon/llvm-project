// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=enforce %libcxx_flags -o %t.enforce
// RUN: not --crash %t.enforce | FileCheck %s --check-prefix=ENFORCE
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=enforce -O2 %libcxx_flags -o %t.enforce2
// RUN: not --crash %t.enforce2 | FileCheck %s --check-prefix=ENFORCE
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -o %t.observe
// RUN: %t.observe | FileCheck %s --check-prefix=OBSERVE
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe -O2 %libcxx_flags -o %t.observe2
// RUN: %t.observe2 | FileCheck %s --check-prefix=OBSERVE

// A precondition that is not constant, on a member function called to
// initialize an automatic, non-constexpr std::initializer_list's backing
// array, is checked at run time: a satisfied call reports nothing, and a
// violating call reports a violation and aborts under enforce and continues
// under observe, both for a constexpr function (peek) and for a non-constexpr
// one (peek_rt).  The compile-time half, with no contract diagnostic, is
// ../init-list-backing-array-contract.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-init-list-backing-array-contract.C

#include <contracts>
#include <cstdio>
#include <initializer_list>

static int reports;

void handle_contract_violation(const std::contracts::contract_violation &v) {
  ++reports;
  std::printf("violation: %s\n", v.comment());
  std::fflush(stdout);
}

struct R {
  int n;
  constexpr int peek(int o) const pre(o < n) { return o; }
  int peek_rt(int o) const pre(o < n) { return o; }
};

[[gnu::noinline]] unsigned g(const R &r, int o) {
  std::initializer_list<int> l{r.peek(o)};
  return l.size();
}

[[gnu::noinline]] unsigned h(const R &r, int o) {
  std::initializer_list<int> l{r.peek_rt(o)};
  return l.size();
}

int main() {
  R r{2};
  std::printf("satisfied %u %u reports=%d\n", g(r, 0), h(r, 1), reports);
  std::fflush(stdout);
  // ENFORCE: satisfied 1 1 reports=0
  // OBSERVE: satisfied 1 1 reports=0

  unsigned a = g(r, 2);
  // ENFORCE-NEXT: violation: o < n
  // ENFORCE-NOT: after
  // OBSERVE-NEXT: violation: o < n
  std::printf("after peek %u reports=%d\n", a, reports);
  std::fflush(stdout);
  // OBSERVE-NEXT: after peek 1 reports=1

  unsigned b = h(r, 3);
  // OBSERVE-NEXT: violation: o < n
  std::printf("after peek_rt %u reports=%d\n", b, reports);
  // OBSERVE-NEXT: after peek_rt 1 reports=2
}
