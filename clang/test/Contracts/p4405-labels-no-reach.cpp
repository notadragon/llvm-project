// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 -fcontract-evaluation-semantic=enforce %libcxx_flags -fsyntax-only -Xclang -verify %s

// P4405: prove and diagnose are reached only from themselves.  A label that
// allows nothing but prove and diagnose leaves an enforce contract with no
// semantic the best fit reaches, which is an error, rather than making it
// prove or diagnose -- or leaving it enforce, outside the allowed set.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-labels-no-reach.C

#include <contracts>

using std::contracts::evaluation_semantic;
using std::contracts::evaluation_semantic_set;

struct proving_only {
  using assertion_control_object = proving_only;
  static constexpr evaluation_semantic_set allowed_semantics{
      evaluation_semantic::prove, evaluation_semantic::diagnose};
};
constexpr proving_only l{};

int f(int x) pre<l>(x > 0) { return x; } // expected-error {{no valid evaluation semantic for contract assertion}}

// REQUIRES: contracts-libcxx
