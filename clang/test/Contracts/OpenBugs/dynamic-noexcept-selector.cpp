// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p4298 -fcontract-configuration-file=%S/dynamic-noexcept-selector.json %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-32 in this fork's open-issues/; GCC has it too): with
// -fcontracts-p4298, a P3595 dynamic selector that returns noexcept_observe
// (or noexcept_enforce) is treated as an unknown value, so the violation is
// reported as enforce and the program terminates instead of continuing.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-dynamic-noexcept-selector.C

#include <contracts>

using std::contracts::evaluation_semantic;

extern "C" evaluation_semantic open_bug_dynamic_noexcept_sel() {
  return evaluation_semantic::noexcept_observe;
}

static int violations = 0;
void handle_contract_violation(const std::contracts::contract_violation &v) {
  if (v.semantic() == evaluation_semantic::noexcept_observe)
    ++violations;
}

void f(int x) pre(x > 0) {}

int main() {
  f(-1); // noexcept_observe: continues
  if (violations != 1)
    __builtin_abort();
}
