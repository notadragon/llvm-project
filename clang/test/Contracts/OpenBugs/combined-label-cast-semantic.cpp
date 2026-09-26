// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-533 in this fork's open-issues/; GCC has it too):
// semantic_computation_label only requires
// evaluation_semantic(t.compute_semantic(s)), a functional cast, so a label
// whose compute_semantic returns int, or a class with an explicit conversion,
// satisfies it.  The combined label assigns the result to an
// evaluation_semantic without the cast and is rejected.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-combined-label-cast-semantic.C

#include <contracts>

using std::contracts::evaluation_semantic;
namespace L = std::contracts::labels;

struct int_sem_t {
  using assertion_control_object = int_sem_t;
  constexpr int compute_semantic(evaluation_semantic) const { return 2; }
};
constexpr int_sem_t int_sem{};

struct Sem {
  constexpr explicit operator evaluation_semantic() const {
    return evaluation_semantic::observe;
  }
};
struct expl_sem_t {
  using assertion_control_object = expl_sem_t;
  constexpr Sem compute_semantic(evaluation_semantic) const { return {}; }
};
constexpr expl_sem_t expl_sem{};

static_assert(L::semantic_computation_label<int_sem_t>);
static_assert(L::semantic_computation_label<expl_sem_t>);

constexpr auto c1 = int_sem | L::review;
constexpr auto c2 = expl_sem | L::review;
constexpr evaluation_semantic r1 =
    c1.compute_semantic(evaluation_semantic::enforce);
constexpr evaluation_semantic r2 =
    c2.compute_semantic(evaluation_semantic::enforce);
