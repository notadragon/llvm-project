// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=enforce -fcontract-group-evaluation-semantic=safety:observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-540 in this fork's open-issues/; GCC has it too): a label
// whose group_names is a `const char* const[]' or a
// `std::array<const char*, N>' satisfies labels::identification_label, but the
// names are never read, so the group's configured semantic (observe here) is
// ignored and the default enforce terminates the program.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-group-names-pointer-array.C

#include <contracts>
#include <array>

static int violations = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++violations;
}

struct ptr_array_t {
  using assertion_control_object = ptr_array_t;
  static constexpr const char *const group_names[] = {"safety"};
};
constexpr ptr_array_t ptr_array{};

struct std_array_t {
  using assertion_control_object = std_array_t;
  static constexpr std::array<const char *, 1> group_names = {"safety"};
};
constexpr std_array_t std_array{};

static_assert(std::contracts::labels::identification_label<ptr_array_t>);
static_assert(std::contracts::labels::identification_label<std_array_t>);

void f(int x) pre<ptr_array>(x > 0) {}
void g(int x) pre<std_array>(x > 0) {}

int main() {
  f(-1);
  g(-1);
  return violations == 2 ? 0 : 1;
}
