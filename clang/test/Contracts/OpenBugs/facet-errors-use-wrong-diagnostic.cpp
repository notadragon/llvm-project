// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *

// OPEN BUG (CLANG-27 in this fork's open-issues/): two P3400 label errors are
// reported through err_typecheck_bool_condition with a sentence as its
// argument, so this one reads "value of type compute_semantic result is not in
// the allowed evaluation semantics is not contextually convertible to 'bool'".
// The anchored match below fails until the message is its own.  If the fix
// words it differently, update the expectation.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-facet-diagnostic-text.C
// (GCC's wording is correct; it passes).

#include <contracts>

using std::contracts::evaluation_semantic;

struct bad_t {
  using assertion_control_object = bad_t;
  static constexpr std::contracts::evaluation_semantic_set allowed_semantics{
      evaluation_semantic::observe};
  constexpr evaluation_semantic compute_semantic(evaluation_semantic) const {
    return evaluation_semantic::enforce;
  }
};
constexpr bad_t bad{};

// expected-error-re@+1 {{{{^}}{{'?}}compute_semantic{{'?}} result is not in the allowed evaluation semantics}}
void f(int x) pre<bad>(x > 0) {}
