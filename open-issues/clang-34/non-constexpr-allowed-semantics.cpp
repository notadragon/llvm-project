// CLANG-34: allowed_semantics whose contains is not constexpr.
// Expected: an error that the allowed_semantics facet must be usable in a
// constant expression.  Actual: accepted silently, treated as unrestricted.
// (Positive control: make contains constexpr and the out-of-set
// compute_semantic result is diagnosed.)
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3400 -fsyntax-only
#include <contracts>
using std::contracts::evaluation_semantic;
struct only_observe_set {
  bool contains (evaluation_semantic s) const { return s == evaluation_semantic::observe; }
};
struct label_t {
  using assertion_control_object = label_t;
  static constexpr only_observe_set allowed_semantics{};
  constexpr evaluation_semantic compute_semantic (evaluation_semantic) const
  { return evaluation_semantic::enforce; }
};
constexpr label_t label{};
void f (int x) pre<label> (x > 0) {}
