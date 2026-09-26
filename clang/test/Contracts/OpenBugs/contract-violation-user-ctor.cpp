// RUN: %clangxx -std=c++26 -fcontracts %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *

// OPEN BUG (CLANG-537 in this fork's open-issues/; GCC has it too):
// std::contracts::contract_violation has "no user-accessible constructor"
// ([support.contract.violation]), but libc++ declares a public constructor
// taking the ABI chain pointer, so user code can fabricate a violation.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-violation-user-ctor.C

#include <contracts>

void f() {
  std::contracts::contract_violation v(nullptr); // expected-error-re {{{{.+}}}}
}
