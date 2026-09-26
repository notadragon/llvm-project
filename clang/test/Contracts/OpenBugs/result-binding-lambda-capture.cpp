// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-506 in this fork's open-issues/): a result binding is a
// local entity ([basic.pre]) and is captured by a lambda in the
// postcondition that names it.  Clang builds no capture: at run time the
// lambda reads an unrelated frame slot, so f1 and f2 report violations that
// do not exist, and in constant evaluation the call is not a constant
// expression.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-result-binding-lambda-capture.C,
// an expected pass.

#include <contracts>

static int handled = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++handled;
}

int f1() post(r: [&] { return r; }() == 5) { return 5; }
int f2() post(r: [=] { return r; }() == 5) { return 5; }
int f3() post(r: [&] { return r; }() == 6) { return 5; } // violation

constexpr int c1() post(r: [&] { return r; }() == 5) { return 5; }
static_assert(c1() == 5);

int main() {
  f1();
  f2();
  if (handled != 0)
    __builtin_abort();
  f3();
  if (handled != 1)
    __builtin_abort();
}
