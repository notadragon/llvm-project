// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-605 in this fork's open-issues/): a generic lambda in a
// free function's contract does not capture the parameter or result name it
// names.  Naming the parameter crashes CodeGen; naming the result name is
// rejected ("reference to local variable 'r' declared in enclosing context").
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-generic-lambda-free-function-capture.C,
// an expected pass.

#include <contracts>

static int handled = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++handled;
}

int h(int x) pre([&](auto k) { return x + k; }(1) == 6) { return x; }
int f() post(r: [&](auto k) { return r + k; }(1) == 6) { return 5; }

int main() {
  h(5);
  f();
  if (handled != 0)
    __builtin_abort();
}
