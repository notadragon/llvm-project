// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3400 -fcontracts-p4298 -fcontract-evaluation-semantic=noexcept_enforce %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-564 in this fork's open-issues/; GCC has it too):
// labels::review maps enforce and quick_enforce to observe, but passes
// noexcept_enforce -- also a terminating semantic -- through unchanged, so a
// review-labelled assertion still terminates under -fcontracts-p4298.  The
// violation must be observed (non-terminating) and the program continue.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-review-noexcept-enforce.C

#include <contracts>

static int calls = 0;
static bool terminating = true;
void handle_contract_violation(const std::contracts::contract_violation &v) {
  ++calls;
  terminating = v.is_terminating();
}

int f(int x) pre<std::contracts::labels::review>(x > 0) { return x; }

int main() {
  f(0);
  if (calls != 1 || terminating)
    __builtin_abort();
}
