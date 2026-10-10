// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-allow-assume -fcontract-configuration-file=%S/dynamic-weak-default-assume.json %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-673 in this fork's open-issues/): with
// -fcontracts-allow-assume, a dynamically selected contract whose
// configuration names assume as the default semantic has a weak default
// selector that returns assume -- a value no selector may return -- so every
// check reports an invalid selection as an enforced violation and the
// program terminates.  Under the default the check should do what assume
// does, i.e. what ignore does (notadragon_wg21 DECISIONS.md A14); which way
// to fix it is notadragon_wg21 DECISIONS.md E66.  The C form is
// c-dynamic-weak-default-assume.c, which shares this configuration file.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-dynamic-weak-default-assume.C
// (GCC-690), also xfailed.

#include <contracts>

int violations;

void handle_contract_violation(const std::contracts::contract_violation &) {
  ++violations;
}

int f(int x) pre(x > 0) { return x; }

int main() {
  f(-1);
  return violations;
}

// REQUIRES: contracts-libcxx, native
