// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
// RUN:   -fsanitize=address -fsanitize-semantic=address:noexcept_observe \
// RUN:   %libcxx_flags -o %t && not %t
// XFAIL: *

// OPEN BUG (CLANG-529 in this fork's open-issues/; GCC has it too): with the
// address check routed as noexcept_observe, ASan returns from every routed
// report, including those it builds as fatal, whose callers cannot continue.
// An allocation-size-too-big report returns into malloc, which reports
// out-of-memory and returns null to code that expects success.
// Correct: the program terminates non-zero with at most one handler call
// (after the handler, or on the stock path).  A second handler call exits 0.
//
// Mirror: gcc/testsuite/g++.dg/asan/open-bug-p3100-asan-observe-fatal-oom.C

#include <contracts>
#include <cstdlib>

static int calls = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  if (++calls > 1)
    std::_Exit(0);
}

int main() {
  char *volatile b = static_cast<char *>(std::malloc(std::size_t(1) << 42));
  b[0] = 1;
  return 0;
}
