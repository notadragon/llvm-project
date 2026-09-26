// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
// RUN:   -fsanitize=thread -fsanitize-semantic=thread:noexcept_observe \
// RUN:   %libcxx_flags -o %t && env TSAN_OPTIONS=exitcode=0 %t
// XFAIL: *

// OPEN BUG (CLANG-562 in this fork's open-issues/; GCC has it too): TSan
// contract routing sends every TSan report kind to the contract-violation
// handler as "data-race", including a single-threaded lock-order inversion,
// which is not undefined behaviour.  Only the undefined-behaviour kinds may
// reach the handler; this one belongs on the stock path (a warning).
// exitcode=0 keeps the stock warning from failing the run.
//
// Mirror: gcc/testsuite/g++.dg/tsan/open-bug-p3100-tsan-lock-order-routed.C

#include <contracts>
#include <mutex>

static int calls = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++calls;
}

std::mutex a, b;

int main() {
  {
    std::lock_guard<std::mutex> la(a);
    std::lock_guard<std::mutex> lb(b);
  }
  {
    std::lock_guard<std::mutex> lb(b); // inverted order, one thread
    std::lock_guard<std::mutex> la(a);
  }
  if (calls != 0)
    __builtin_abort();
}
