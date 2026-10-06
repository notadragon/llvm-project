// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3098 \
// RUN:   -fcontract-evaluation-semantic=observe %libcxx_flags -o %t
// RUN: %t

// A postcondition capture (P3098) on a declaration that is not the
// definition is initialized from the parameter the call passes, through the
// definition (whose parameter has another name here).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-p3098-capture-on-declaration.C
// in the gnu_gcc fork, the watch test for GCC's GCC-658 (GCC reads the
// declaration's parameter).

#include <contracts>

static int violations = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++violations;
}

int g(int a) post [old = a] (old > 0);
int g(int y) { return y; }

int main() {
  g(1);
  if (violations != 0)
    return 1;
  g(0);
  if (violations != 1)
    return 2;
  return 0;
}
