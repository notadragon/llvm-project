// CLANG-25, shape 2: compute_semantic taking auto.
// Expected: compiles; f2(-1) observes.  Actual: the argument arrives as
// unsigned char, so the facet body's comparison is rejected.
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=enforce
#include <contracts>
using std::contracts::evaluation_semantic;
struct generic_t {
  using assertion_control_object = generic_t;
  constexpr evaluation_semantic compute_semantic (auto s) const
  { return s == evaluation_semantic::enforce ? evaluation_semantic::observe : s; }
};
constexpr generic_t generic{};
static_assert (std::contracts::labels::semantic_computation_label<generic_t>);
void handle_contract_violation (const std::contracts::contract_violation&) {}
void f2 (int x) pre<generic> (x > 0) {}
int main () { f2 (-1); }
