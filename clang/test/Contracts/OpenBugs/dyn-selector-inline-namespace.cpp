// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-configuration-file=%S/dyn-selector-inline-namespace.json %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-596 in this fork's open-issues/; GCC has it too): a P3595
// "C++"-linkage selector named "lib::my_sel" whose definition is in an inline
// namespace lib::v1 is hand-mangled from the configured string without name
// lookup, so the check references _ZN3lib6my_selEv while the definition is
// _ZN3lib2v16my_selEv, and the program fails to link.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-dyn-selector-inline-namespace.C,
// where it fails the same way.

#include <contracts>

namespace lib {
inline namespace v1 {
std::contracts::evaluation_semantic my_sel() {
  return std::contracts::evaluation_semantic::observe;
}
} // namespace v1
} // namespace lib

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
