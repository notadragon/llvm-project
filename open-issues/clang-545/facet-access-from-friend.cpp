// CLANG-545: a private compute_semantic is not a facet (the library concept
// semantic_computation_label is false for it), but it is honoured when the
// contract is written inside a friend of the label.
//
//   clang++ -std=c++26 -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe \
//     facet-access-from-friend.cpp && ./a.out; ./a.out x
//
// Expected: both runs observe the violation and exit 0.  Seen: "./a.out"
// (contract in the friend User) aborts -- the private facet turned observe
// into enforce; "./a.out x" (namespace-scope g) exits 0.  GCC behaves the
// same.
#include <contracts>
using std::contracts::evaluation_semantic;
static int v = 0;
void handle_contract_violation (const std::contracts::contract_violation &) { ++v; }
struct L {
  using assertion_control_object = L;
private:
  constexpr evaluation_semantic compute_semantic (evaluation_semantic) const
  { return evaluation_semantic::enforce; }
  friend struct User;
};
constexpr L lbl{};
static_assert (!std::contracts::labels::semantic_computation_label<L>);
struct User { static void f (int x) pre<lbl> (x > 0) {} };
void g (int x) pre<lbl> (x > 0) {}
int main (int argc, char **)
{
  if (argc == 1) User::f (-1); else g (-1);
  return v == 1 ? 0 : 1;
}
