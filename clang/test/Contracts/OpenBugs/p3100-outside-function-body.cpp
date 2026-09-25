// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontract-configuration-file=%S/p3100-outside-function-body.json %libcxx_flags -o %t && %t

// Mirror of an open GCC bug (GCC-60 in that fork): GCC emits no P3100 check
// for a division in a namespace-scope initializer or a default member
// initializer.  Clang checks both, and this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-p3100-outside-function-body.C

#include <contracts>

static int violations = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++violations;
}

volatile int z = 0;
int g = 10 / z;                     // namespace-scope initializer
struct S { int m = 10 / z; };       // default member initializer

int main() {
  int l = 10 / z;
  S s;
  if (violations != 3 || g != 0 || l != 0 || s.m != 0)
    __builtin_abort();
}
