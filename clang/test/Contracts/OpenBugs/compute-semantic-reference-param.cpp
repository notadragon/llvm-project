// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=enforce %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-25 in this fork's open-issues/; fixed in the GCC fork): a
// compute_semantic facet taking `const evaluation_semantic&' satisfies the
// library concept, but callLabelMethod builds its argument as a cast to the
// parameter's (reference) type and fails an assertion in Expr::setType.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p3400-compute-semantic-reference-param.C

#include <contracts>

using std::contracts::evaluation_semantic;

struct by_ref_t {
  using assertion_control_object = by_ref_t;
  constexpr evaluation_semantic
  compute_semantic(const evaluation_semantic &s) const {
    return s == evaluation_semantic::enforce ? evaluation_semantic::observe : s;
  }
};
constexpr by_ref_t by_ref{};
static_assert(std::contracts::labels::semantic_computation_label<by_ref_t>);

static int violations = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++violations;
}

void f(int x) pre<by_ref>(x > 0) {}

int main() {
  f(-1); // enforce -> observe: continues
  if (violations != 1)
    __builtin_abort();
}
