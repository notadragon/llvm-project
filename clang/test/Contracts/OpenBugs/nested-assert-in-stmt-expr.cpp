// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-499 in this fork's open-issues/): a contract_assert inside a
// GNU statement expression in another contract_assert's predicate fails the
// assertion in Sema::PushContractScope, which keys the active contract scope
// by DeclContext.  CodeGen's contract emission is not re-entrant either, so
// this is a run test: the fix has to get through both.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-nested-assert-in-stmt-expr.C,
// an expected pass.

#include <contracts>

static int handled = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++handled;
}

int f(int x) {
  contract_assert(__extension__({ contract_assert(x > 1); x > 0; }));
  return x;
}

int main() {
  f(2);
  if (handled != 0)
    __builtin_abort();
  f(1);   // the nested assertion fails, the outer one holds
  if (handled != 1)
    __builtin_abort();
}
