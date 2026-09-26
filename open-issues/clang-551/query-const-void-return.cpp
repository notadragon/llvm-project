// g-b: a `query' member returning `const void*' is not a queryable_label
// facet (the concept requires decltype(query(...)) to be exactly void*), so
// query_control_object must find nothing.  Expected: "r=null".
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe query-const-void-return.cpp -Wl,-rpath,$G/lib64 -lstdc++exp
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe query-const-void-return.cpp
#include <contracts>
#include <cstdio>
struct L {
  using assertion_control_object = L;
  static constexpr int key = 1;
  const void* query (const void* k, std::size_t) const
  { return k == &key ? "found" : nullptr; }
};
static_assert (!std::contracts::labels::queryable_label<L>);
constexpr L lab{};
void handle_contract_violation (const std::contracts::contract_violation& v)
{
  const void* r = v.query_control_object (&L::key);
  std::printf ("r=%s\n", r ? (const char*) r : "null");
}
void f (int x) pre<lab> (x > 0) {}
int main () { f (0); }
