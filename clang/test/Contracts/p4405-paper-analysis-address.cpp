// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 -O2 %libcxx_flags -S -emit-llvm -o /dev/null -Xclang -verify %s
// REQUIRES: contracts-libcxx

// D4405R0, "The Analysis Evaluation" (taking the address of a function whose
// preconditions must be proven): calls of always_prove's f are proven and
// taking its address is an error; taking always_diagnose's g's address is
// a warning.  The paper's example, with its comments.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-paper-analysis-address.C

#include <contracts>

using std::contracts::evaluation_semantic;
using std::contracts::evaluation_semantic_set;

// The paper's always_prove label, and always_diagnose, "defined the same
// way".
struct always_prove_t {
  using assertion_control_object = always_prove_t;
  static constexpr evaluation_semantic_set
    allowed_semantics = {evaluation_semantic::prove};
};
constexpr always_prove_t always_prove{};
struct always_diagnose_t {
  using assertion_control_object = always_diagnose_t;
  static constexpr evaluation_semantic_set
    allowed_semantics = {evaluation_semantic::diagnose};
};
constexpr always_diagnose_t always_diagnose{};

void f(int x) pre<always_prove>(x > 0);  // expected-note {{precondition here}}
void g(int x) pre<always_diagnose>(x > 0);  // expected-note {{precondition here}}

void h()
{
  f(1);  // OK, proven
  void (*pf)(int) = &f;  // Error, calls through `pf` cannot be proven expected-error {{taking the address of 'f', whose precondition must be proven at each call}}
  void (*pg)(int) = &g;  // OK, warns: calls through `pg` are not analyzed expected-warning {{calls through the address of 'g' do not analyze its preconditions}}
  (void) pf; (void) pg;
}
