// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3400 \
// RUN:   -fcontract-evaluation-semantic=ignore \
// RUN:   %libcxx_flags -o %t && %t
// REQUIRES: contracts-libcxx, native
// XFAIL: *

// OPEN BUG (CLANG-828 in this fork's open-issues/): a label whose
// compute_semantic returns int is not a computed-semantics control type
// ([basic.contract.control]: the result must be convertible to
// evaluation_semantic, and int converts only explicitly), so its
// compute_semantic does not take part in choosing the semantic
// ([basic.contract.eval]) and the configured ignore applies.  Sema's
// callLabelMethod builds the call, constant-evaluates it and accepts any
// integer result, so the label turns ignore into observe and the handler
// runs.  The concept half is
// semantic-computation-label-explicit-conversion.cpp.
//
// GCC: twin being recorded in parallel.

#include <contracts>

using std::contracts::evaluation_semantic;

static int violations = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++violations;
}

struct int_sem_t {
  using assertion_control_object = int_sem_t;
  constexpr int compute_semantic(evaluation_semantic) const {
    return int(evaluation_semantic::observe);
  }
};
constexpr int_sem_t int_sem{};

void f(int x) pre<int_sem>(x > 0) {}

int main() {
  f(-1);
  return violations == 0 ? 0 : 1; // violations is 1 today: CLANG-828
}
