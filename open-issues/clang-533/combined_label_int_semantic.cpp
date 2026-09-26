// semantic_computation_label only requires
// evaluation_semantic(t.compute_semantic(s)) -- a functional cast, which
// accepts an int result (and an explicit conversion operator).  The combined
// label assigns the result straight into an evaluation_semantic, so such a
// label satisfies the concept but cannot be combined.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3400 -fsyntax-only combined_label_int_semantic.cpp
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3400 -fsyntax-only combined_label_int_semantic.cpp
#include <contracts>
using std::contracts::evaluation_semantic;
namespace L = std::contracts::labels;
struct int_sem_t {
  using assertion_control_object = int_sem_t;
  constexpr int compute_semantic(evaluation_semantic) const { return 2; } // observe
};
constexpr int_sem_t int_sem{};
struct Sem { constexpr explicit operator evaluation_semantic() const { return evaluation_semantic::observe; } };
struct expl_sem_t {
  using assertion_control_object = expl_sem_t;
  constexpr Sem compute_semantic(evaluation_semantic) const { return {}; }
};
constexpr expl_sem_t expl_sem{};
static_assert(L::semantic_computation_label<int_sem_t>);
static_assert(L::semantic_computation_label<expl_sem_t>);
constexpr auto c1 = int_sem | L::review;     // concept admits both operands
constexpr auto c2 = expl_sem | L::review;
constexpr evaluation_semantic r1 = c1.compute_semantic(evaluation_semantic::enforce);
constexpr evaluation_semantic r2 = c2.compute_semantic(evaluation_semantic::enforce);
