// RUN: %clangxx -std=c++26 -fcontracts %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *
// expected-no-diagnostics

// Mirror of an open GCC bug (GCC-58 in that fork): a deleted
// ::handle_contract_violation crashes GCC.  Clang rejects it today, but only
// because libc++'s <contracts> declares the handler first ("deleted
// definition must be first declaration") -- that is CLANG-30 in this fork's
// open-issues/, which is why this is xfailed.  With CLANG-30 fixed this
// passes, unless CLANG-29 (should a deleted handler be diagnosed?) decides
// otherwise, in which case change the expectation.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-deleted-violation-handler.C

#include <contracts>

void handle_contract_violation(const std::contracts::contract_violation &) = delete;

int main() {}
