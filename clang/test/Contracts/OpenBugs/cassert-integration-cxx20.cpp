// RUN: %clangxx -std=c++20 %s -fcontracts-p3290 %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-534 in this fork's open-issues/): libc++ defines
// __cpp_lib_assert_can_use_contracts under -fcontracts-p3290 in C++20, but
// <cassert> integrates assert only from C++26 on, so a failed assert goes to
// the C library's abort instead of the contract-violation handler.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-cassert-integration-cxx20.C
// (expected pass: libstdc++ integrates from C++20).

#include <version>
#define __STDC_WANT_ASSERT_USES_CONTRACTS__ 1
#include <cassert>
#include <contracts>
#include <cstdlib>

#ifndef __cpp_lib_assert_can_use_contracts
#error "__cpp_lib_assert_can_use_contracts not defined"
#endif

void handle_contract_violation(const std::contracts::contract_violation &v) {
  if (v.kind() == std::contracts::assertion_kind::cassert)
    std::_Exit(0);
}

int main() {
  int zero = 0;
  assert(zero == 1);
  return 1;
}
