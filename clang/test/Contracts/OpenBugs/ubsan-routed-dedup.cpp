// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
// RUN:   -fsanitize=signed-integer-overflow \
// RUN:   -fsanitize-semantic=signed-integer-overflow:noexcept_observe \
// RUN:   %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-561 in this fork's open-issues/; GCC has it too): a UBSan
// check routed to the contract-violation handler at noexcept_observe calls
// the handler only for the first violation at a source location, because
// UBSan's per-location dedup (SourceLocation::acquire, ignoreReport) runs
// before the report is routed.  Each violation must call the handler.
//
// Mirror: gcc/testsuite/g++.dg/ubsan/open-bug-p3100-ubsan-routed-dedup.C

#include <contracts>
#include <climits>

static int calls = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++calls;
}

__attribute__((noinline)) int add(int x) { return x + 1; }

int main() {
  for (int i = 0; i < 3; ++i)
    add(INT_MAX);
  if (calls != 3)
    __builtin_abort();
}
