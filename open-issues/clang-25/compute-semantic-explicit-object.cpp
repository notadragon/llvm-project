// CLANG-25, shape 3: compute_semantic with an explicit object parameter.
// Expected: compiles; f3(-1) observes.  Actual: assertion failure in
// Expr::setType, "Expressions can't have reference type".
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=enforce
#include <contracts>
using std::contracts::evaluation_semantic;
struct xobj_t {
  using assertion_control_object = xobj_t;
  constexpr evaluation_semantic compute_semantic (this const xobj_t&, evaluation_semantic s)
  { return s == evaluation_semantic::enforce ? evaluation_semantic::observe : s; }
};
constexpr xobj_t xobj{};
static_assert (std::contracts::labels::semantic_computation_label<xobj_t>);
static int violations = 0;
void handle_contract_violation (const std::contracts::contract_violation&) { ++violations; }
void f3 (int x) pre<xobj> (x > 0) {}
int main () { f3 (-1); return violations == 1 ? 0 : 1; }
