// CLANG-27: two P3400 label errors are reported through
// err_typecheck_bool_condition, so the message reads:
//   error: value of type compute_semantic result is not in the allowed
//   evaluation semantics is not contextually convertible to 'bool'
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3400 -fsyntax-only
#include <contracts>
using std::contracts::evaluation_semantic;
struct bad_t {
  using assertion_control_object = bad_t;
  static constexpr std::contracts::evaluation_semantic_set allowed_semantics
    {evaluation_semantic::observe};
  constexpr evaluation_semantic compute_semantic (evaluation_semantic) const
  { return evaluation_semantic::enforce; }
};
constexpr bad_t bad{};
void f (int x) pre<bad> (x > 0) {}
