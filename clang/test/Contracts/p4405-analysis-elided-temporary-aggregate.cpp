// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 -O0 %libcxx_flags -S -emit-llvm -o /dev/null -Xclang -verify %s
// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 -O2 %libcxx_flags -S -emit-llvm -o /dev/null -Xclang -verify %s
// REQUIRES: contracts-libcxx

// D4405 ("The Analysis Evaluation"): when an aggregate's initialization
// throws part-way, the members already built are destroyed; that cleanup is
// a destructor call made in the initialization, so it has an analysis
// evaluation whatever the aggregate's storage duration: in a function, for
// a static local, at namespace scope and for a static data member (the
// static initialization function makes the call).  The member's own
// initializer is elided (`DP()', `make()'), so it adds nothing.  A's
// implicit destructor's call of `~DP' is analyzed in A's destructor, once.
// Without optimization (folding) and with it (the proof shadow), where
// nothing can prove `g > 0'.  Code generation, not -fsyntax-only.
//
// gnu_gcc's test uses always_prove; here the precondition is
// always_diagnose, as in p4405-analysis-elided-temporary.cpp, so every
// diagnostic is a -Wcontract-unproven warning.  `~A' has no precondition of
// its own, so the variables of static storage duration get no address-of
// diagnostic; Clang gives A's implicit destructor no "synthesized method"
// note.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-analysis-elided-temporary-aggregate.C

#include <contracts>

using std::contracts::evaluation_semantic;
using std::contracts::evaluation_semantic_set;

struct always_diagnose_t {
  using assertion_control_object = always_diagnose_t;
  static constexpr evaluation_semantic_set
    allowed_semantics{evaluation_semantic::diagnose};
};
constexpr always_diagnose_t always_diagnose{};

int g;

struct DP {
  DP();
  ~DP() pre<always_diagnose>(g > 0); // expected-note 6 {{the predicate of the contract assertion}}
};
DP make();
int thr();
struct A { DP p; int i; }; // expected-warning {{contract assertion cannot be proven}}

// Namespace scope.
A na{DP(), thr()}; // expected-warning {{contract assertion cannot be proven}}
A nb{make(), thr()}; // expected-warning {{contract assertion cannot be proven}}
struct SA { static A sa; };
A SA::sa{DP(), thr()}; // expected-warning {{contract assertion cannot be proven}}

// In a function.
void f() {
  A b{DP(), thr()}; // expected-warning {{contract assertion cannot be proven}}
  static A c{DP(), thr()}; // expected-warning {{contract assertion cannot be proven}}
  (void)b;
  (void)c;
}
