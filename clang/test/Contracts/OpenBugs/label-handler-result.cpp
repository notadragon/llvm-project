// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *

// OPEN BUG (CLANG-618).  GCC has it too (GCC-622; mirror
// gcc/testsuite/g++.dg/contracts/cpp26/open-bug-label-handler-result.C).
//
// A handle_contract_violation whose result is neither void nor convertible
// to violation_handled is taken as the label's local_violation_label facet
// and rejected ("converting 'int' to incompatible type").  The concept
// requires void or convertible to violation_handled, so this label has no
// such facet and the program is well formed.
// expected-no-diagnostics

#include <contracts>

struct lab_t {
  using assertion_control_object = lab_t;
  int handle_contract_violation(const std::contracts::contract_violation &) const {
    return 1;
  }
};
constexpr lab_t lab{};

int f(int x) pre<lab>(x > 0) { return x; }
