// CLANG-31: a deducing-this template compute_semantic inherited from a base.
// Expected: f(-1) observes and the program exits 0.  Actual: the facet is
// silently ignored, enforce stands, and the program aborts (rc 134).
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=enforce
#include <contracts>
using std::contracts::evaluation_semantic;
struct compute_base {
  template <class Self>
  constexpr evaluation_semantic compute_semantic (this const Self&, evaluation_semantic s)
  { return s == evaluation_semantic::enforce ? evaluation_semantic::observe : s; }
};
struct derived_t : compute_base { using assertion_control_object = derived_t; };
constexpr derived_t derived{};
static_assert (std::contracts::labels::semantic_computation_label<derived_t>);
static_assert (derived.compute_semantic (evaluation_semantic::enforce) == evaluation_semantic::observe);
static int violations = 0;
void handle_contract_violation (const std::contracts::contract_violation&) { ++violations; }
void f (int x) pre<derived> (x > 0) {}
int main () { f (-1); return violations == 1 ? 0 : 1; }
