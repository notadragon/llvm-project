// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-configuration-file=%S/dyn-selector-leading-scope.json %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-498 in this fork's open-issues/; GCC has it too): a P3595
// "C++"-linkage selector named "::my_sel" is hand-mangled by splitting on "::",
// keeping the empty first component, so the check references _ZN06my_selEv
// while the definition is _Z6my_selv, and the program fails to link.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-dyn-selector-leading-scope.C,
// where it fails the same way.

#include <contracts>

std::contracts::evaluation_semantic my_sel() {
  return std::contracts::evaluation_semantic::observe;
}

static int handled = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++handled;
}

void f(int x) pre(x > 0) {}

int main() {
  f(-1);   // observe (from the selector): continues
  if (handled != 1)
    __builtin_abort();
}
