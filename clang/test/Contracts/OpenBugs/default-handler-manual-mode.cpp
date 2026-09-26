// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3290 %libcxx_flags -o %t && %t 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-528 in this fork's open-issues/): the libc++ default
// violation handler prints "exited via exception" for every detection mode
// other than predicate_false, so a P3290 manual violation (detection mode
// unspecified: nothing was evaluated, nothing threw) is reported as a
// throwing predicate.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-default-handler-manual-mode.C
// (expected pass: libstdc++ prints "mode: unspecified").

#include <contracts>

int main() {
  std::contracts::handle_observed_contract_violation("manual check");
  return 0;
}

// CHECK: manual check
// CHECK-NOT: exited via exception
