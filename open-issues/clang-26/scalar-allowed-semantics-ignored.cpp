// CLANG-26: an allowed_semantics facet that is a single evaluation_semantic is
// ignored.  Expected: enforce is clamped to observe, f(-1) returns and the
// program exits 0.  Actual: enforce stands and the program aborts.
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=enforce
#include <contracts>
using std::contracts::evaluation_semantic;
struct only_observe_t {
  using assertion_control_object = only_observe_t;
  static constexpr evaluation_semantic allowed_semantics = evaluation_semantic::observe;
};
constexpr only_observe_t only_observe{};
static_assert (std::contracts::labels::allowed_semantics_label<only_observe_t>);
void handle_contract_violation (const std::contracts::contract_violation&) {}
void f (int x) pre<only_observe> (x > 0) {}
int main () { f (-1); }
