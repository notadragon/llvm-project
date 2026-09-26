// g-b: a prvalue label `pre<L{}>` whose facets are non-const member
// functions.  The library concepts probe a `const _Tp`, so a non-const member
// is not a facet (GCC's own near-miss warning says so for an lvalue label);
// the facets must be ignored whether the label is an lvalue or a prvalue.
// Expected: both calls print "global handler", comment=[x > 0].
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe prvalue-label-nonconst-facet.cpp -Wl,-rpath,$G/lib64 -lstdc++exp
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe prvalue-label-nonconst-facet.cpp
#include <contracts>
#include <cstdio>
struct L {
  using assertion_control_object = L;
  void handle_contract_violation (const std::contracts::contract_violation&)
  { std::printf ("local (non-const) handler\n"); }
  constexpr const char* compute_comment (const char*) { return "nonconst"; }
};
constexpr L lv{};
void handle_contract_violation (const std::contracts::contract_violation& v)
{ std::printf ("global handler, comment=[%s]\n", v.comment ()); }
void f_lvalue (int x) pre<lv> (x > 0) {}
void f_prvalue (int x) pre<L{}> (x > 0) {}
static_assert (!std::contracts::labels::local_violation_label<L>);
static_assert (!std::contracts::labels::compute_comment_label<L>);
int main () { f_lvalue (0); f_prvalue (0); }
