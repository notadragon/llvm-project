// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=enforce %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-26 in this fork's open-issues/; GCC has it too): an
// allowed_semantics facet that is a single evaluation_semantic satisfies the
// concept (evaluation_semantic_set is constructible from one) but is treated
// as unrestricted, so the configured enforce is not clamped to observe.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-scalar-allowed-semantics.C

#include <contracts>

using std::contracts::evaluation_semantic;

struct only_observe_t {
  using assertion_control_object = only_observe_t;
  static constexpr evaluation_semantic allowed_semantics =
      evaluation_semantic::observe;
};
constexpr only_observe_t only_observe{};
static_assert(std::contracts::labels::allowed_semantics_label<only_observe_t>);

static int violations = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++violations;
}

void f(int x) pre<only_observe>(x > 0) {}

int main() {
  f(-1); // clamped to observe: continues
  if (violations != 1)
    __builtin_abort();
}
