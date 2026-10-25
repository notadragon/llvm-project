// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 \
// RUN:   -fcontract-evaluation-semantic=enforce %libcxx_flags -fsyntax-only \
// RUN:   -Xclang -verify %s
// REQUIRES: contracts-libcxx
// XFAIL: *

// OPEN BUG (CLANG-839 in this fork's open-issues/): when the adjustment of a
// semantic to a label's allowed set reaches ignore's level and ignore is not
// allowed, it should try diagnose, then prove, before moving to another
// level (D3595R1, "Adjusting a Semantic to the Allowed Set").  Today no
// semantic other than prove and diagnose themselves ever adjusts to either,
// so an enforce contract whose label allows only prove (or only diagnose)
// has no valid evaluation semantic.  Under -fsyntax-only nothing is proved,
// so once fixed nothing is diagnosed and the test passes.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-p4405-fallback-prove-diagnose.C
// (gnu_gcc GCC-908).  EDG: edgcpp_compiler EDG-137.

// expected-no-diagnostics

#include <contracts>

using std::contracts::evaluation_semantic;
using std::contracts::evaluation_semantic_set;
using enum evaluation_semantic;

template <evaluation_semantic... S>
struct allow {
  using assertion_control_object = allow;
  static constexpr evaluation_semantic_set allowed_semantics{S...};
};

constexpr allow<prove> prove_only{};
constexpr allow<diagnose> diagnose_only{};
constexpr allow<enforce, prove> enforce_or_prove{};

// Control: an allowed enforce is kept.
int c(int x) pre<enforce_or_prove>(x > 0) { return x; }

int a() pre<prove_only>(true) { return 0; }
int b() pre<diagnose_only>(true) { return 0; }
