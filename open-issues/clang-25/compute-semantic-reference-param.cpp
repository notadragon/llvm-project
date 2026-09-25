// CLANG-25, shape 1: compute_semantic taking const evaluation_semantic&.
// Expected: compiles; f1(-1) observes.  Actual: assertion failure in
// Expr::setType, "Expressions can't have reference type".
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=enforce
#include <contracts>
using std::contracts::evaluation_semantic;
struct by_ref_t {
  using assertion_control_object = by_ref_t;
  constexpr evaluation_semantic compute_semantic (const evaluation_semantic& s) const
  { return s == evaluation_semantic::enforce ? evaluation_semantic::observe : s; }
};
constexpr by_ref_t by_ref{};
static_assert (std::contracts::labels::semantic_computation_label<by_ref_t>);
void handle_contract_violation (const std::contracts::contract_violation&) {}
void f1 (int x) pre<by_ref> (x > 0) {}
int main () { f1 (-1); }
