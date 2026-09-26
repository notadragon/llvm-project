// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=enforce -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t

// Mirror of an open GCC bug (GCC-562 in that fork): GCC rejects a repeated
// -fcontract-evaluation-semantic= ("may only be specified once").  Clang, like
// stock GCC, accepts it and the last one wins; this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-evaluation-semantic-once.C

#include <contracts>

static int handled = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++handled;
}

int f(int x) pre(x > 0) { return x; }

int main() {
  f(-1); // observe (the last option): continues
  return handled == 1 ? 0 : 1;
}
