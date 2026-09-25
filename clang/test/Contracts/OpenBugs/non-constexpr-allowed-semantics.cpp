// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *

// OPEN BUG (CLANG-34 in this fork's open-issues/; GCC has it too): an
// allowed_semantics facet whose contains is not constexpr cannot be evaluated,
// and extractAllowedMask silently treats it as "no restriction" instead of
// diagnosing it through evaluateFacetConstant, as the other facets are.  Here
// that hides a compute_semantic result (enforce) outside the intended set.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-non-constexpr-allowed-semantics.C

#include <contracts>

using std::contracts::evaluation_semantic;

struct only_observe_set {
  bool contains(evaluation_semantic s) const { // not constexpr
    return s == evaluation_semantic::observe;
  }
};

struct label_t {
  using assertion_control_object = label_t;
  static constexpr only_observe_set allowed_semantics{};
  constexpr evaluation_semantic compute_semantic(evaluation_semantic) const {
    return evaluation_semantic::enforce;
  }
};
constexpr label_t label{};

// expected-error@+1 {{must be usable in a constant expression}}
void f(int x) pre<label>(x > 0) {}
