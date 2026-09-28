// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-607 in this fork's open-issues/): [[clang::contract_semantic]]
// is parsed and stored but nothing reads it, so it has no effect: here its
// `ignore' should override the default observe, and the violation still
// reaches the handler.
//
// No GCC mirror: GCC has no counterpart attribute.

#include <contracts>

static int handled = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++handled;
}

int f(int x) pre [[clang::contract_semantic("ignore")]] (x > 0) { return x; }

int main() {
  f(-1);
  return handled == 0 ? 0 : 1;
}
