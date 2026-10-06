// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3098 \
// RUN:   -fcontract-evaluation-semantic=observe %libcxx_flags -o %t
// RUN: %t

// A lambda in a postcondition may capture a P3098 capture by copy (or by
// reference); it sees the value captured at the call.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-p3098-lambda-copies-capture.C,
// which GCC fails (GCC-640: an ICE in RTL expansion).

#include <contracts>

static int violations = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++violations;
}

int g(int y) post [old = y] ([=] { return old > 0; }()) { return y; }
int h(int &y) post [old = y] ([&] { return old == 1; }()) { return ++y; }

int main() {
  if (g(1) != 1 || violations != 0)
    return 1;
  if (g(-1) != -1 || violations != 1)
    return 2;
  int v = 1;
  if (h(v) != 2 || violations != 1)
    return 3;
  return 0;
}
