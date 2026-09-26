// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// RUN: %clangxx -std=c++26 %s -O2 -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -o %t.o2 && %t.o2
// XFAIL: *

// OPEN BUG (CLANG-514 in this fork's open-issues/; GCC is correct): under
// observe, EvaluateContract reports a violation and succeeds in every
// evaluation mode, so a speculative constant fold of a call that only runs
// at run time succeeds.  CodeGen then emits the folded aggregate initializer
// as a constant and the run-time check disappears: the handler runs for
// neither p nor arr (and Sema warns at compile time about run-time-only calls).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-constexpr-observe-fold-drops-runtime-check.C
// (expected pass).

#include <contracts>

static int n = 0;
void handle_contract_violation(const std::contracts::contract_violation &) { ++n; }

constexpr int f(int x) pre(x > 0) { return x; }
struct P { int v, w; };

int main() {
  P p = {f(-1), 2};        // not manifestly constant-evaluated: checked at run time
  int arr[2] = {f(-2), 3}; // likewise
  if (n != 2 || p.v != -1 || arr[0] != -2)
    __builtin_abort();
}
