// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-487 in this fork's open-issues/): the local-handler and
// query trampolines in CGContracts.cpp hand-build the IR call to the label's
// facet instead of calling it as C++ would.  Here a label query taking its index as `unsigned' hits the IR assertion
// "Calling a function with a bad signature!": the trampoline passes the
// index with a fixed IR type instead of converting it.
// The shape satisfies the P3400 label concept; the facet must run once.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-trampoline-facet-shapes.C,
// an expected pass (GCC calls all six shapes).

#include <contracts>

using std::contracts::contract_violation;

static int local = 0;
static int key;

struct lab_t {
  using assertion_control_object = lab_t;
  void *query(const void *k, unsigned idx) const { ++local; return k == &key && idx == 0 ? &key : nullptr; }
};
constexpr lab_t lab{};

void f(int x) pre<lab>(x > 0) {}

void handle_contract_violation(const contract_violation &v) {
  (void)v.query_control_object(&key, 0);
}

int main() {
  f(-1);
  if (local != 1)
    __builtin_abort();
}
