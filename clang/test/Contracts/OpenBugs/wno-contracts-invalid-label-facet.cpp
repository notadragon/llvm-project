// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -Wno-contracts %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-55 in this fork's open-issues/): the -Wcontracts umbrella in
// DiagnosticGroups.td lists ContractViolation and ContractConfiguration but
// not ContractInvalidLabelFacet, so -Wno-contracts leaves
// -Wcontract-invalid-label-facet on.
//
// No GCC mirror: GCC has no -Wcontracts umbrella (-Wcontracts is an
// unrecognized option there).

#include <contracts>

struct nonconst_t {
  using assertion_control_object = nonconst_t;
  void handle_contract_violation(const std::contracts::contract_violation &) {}
};
constexpr nonconst_t nonconst{};

void f(int x) pre<nonconst>(x > 0) {}
