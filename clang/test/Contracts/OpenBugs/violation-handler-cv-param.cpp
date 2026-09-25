// RUN: %clangxx -std=c++26 -fcontracts %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *

// OPEN BUG (CLANG-24 in this fork's open-issues/; GCC has it too): the
// contract-violation handler's parameter must be exactly "lvalue reference to
// const std::contracts::contract_violation" ([basic.contract.handler]), a
// diagnosable rule, but a reference to const volatile is accepted.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-violation-handler-cv-param.C

#include <contracts>

// expected-error@+1 {{handle_contract_violation}}
void handle_contract_violation(const volatile std::contracts::contract_violation &) {}
