// RUN: %clangxx -std=c++26 -fcontracts %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-30 in this fork's open-issues/): libc++'s <contracts>
// declares ::handle_contract_violation, so a handler defined noexcept -- which
// [basic.contract.handler] explicitly permits -- conflicts with that
// declaration's exception specification and is rejected.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-noexcept-violation-handler.C
// (passes: libstdc++ declares no handler).

#include <contracts>

void handle_contract_violation(const std::contracts::contract_violation &) noexcept {}

int main() {}
