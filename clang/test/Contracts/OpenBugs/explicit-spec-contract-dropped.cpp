// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-553 in this fork's open-issues/; GCC has it too): an
// explicit specialization first declared with a precondition and then
// defined without one (which is allowed) loses the contract.
// ActOnContractsOnFinishFunctionDecl skips inheriting the first
// declaration's contracts for any explicit specialization, though the first
// declaration here is the specialization's own.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-explicit-spec-contract-dropped.C

#include <contracts>

static int reported = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++reported;
}

template <class T> void ft(T x);
template <> void ft<int>(int x) pre(x > 5);
template <> void ft<int>(int x) {}

int main() {
  ft(1);
  if (reported != 1)
    __builtin_abort();
}
