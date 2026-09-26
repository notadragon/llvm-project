// RUN: %clangxx -std=c++26 %s -fcontracts -Wno-contract-configuration -fcontract-configuration-file=%S/unsupported-criterion.json %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-556 in this fork's open-issues/; GCC has it too): P3595
// says a configuration entry with an unsupported match criterion is skipped.
// Clang warns about the unknown "module" key, then keeps the entry with the
// key dropped, so the entry (meant for another module) matches every contract
// and turns f's precondition off.  Once fixed, the violation is enforced and
// the handler, which exits 0, is reached.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-unsupported-criterion.C,
// where it fails the same way.

#include <contracts>
#include <cstdlib>

void handle_contract_violation(const std::contracts::contract_violation &) {
  std::exit(0); // the precondition was checked
}

int f(int x) pre(x > 0) { return x; }

int main() {
  f(-1);
  return 1; // the entry for another module turned the check off
}
