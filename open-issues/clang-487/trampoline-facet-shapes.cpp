// The local-handler / query trampolines (getOrCreateLocalHandlerTrampoline,
// getOrCreateQueryTrampoline) hand-build an IR call with a fixed argument
// list and an int cast of the result, and findDirectMethod skips templates.
// Every shape below satisfies local_violation_label / queryable_label.
//   1  handler with explicit object parameter by value   Clang: assertion (bad signature)
//   2  handler with an extra defaulted parameter         Clang: assertion (bad signature)
//   3  handler is a member template                      Clang: handler silently not called
//   4  handler returns a class convertible to violation_handled  Clang: assertion (invalid cast)
//   5  query(const void*, unsigned)                      Clang: assertion (param type)
//   6  query(const void*, auto)                          Clang: query silently not called
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe -DCASE=N trampoline-facet-shapes.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe -DCASE=N trampoline-facet-shapes.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Expect: "local=1" for every N (GCC: all pass).
#include <contracts>
#include <cstdio>
using std::contracts::contract_violation;
static int local = 0;
static int key;
#if CASE == 1
struct lab_t {
  using assertion_control_object = lab_t;
  void handle_contract_violation(this lab_t, const contract_violation &) { ++local; }
};
#elif CASE == 2
struct lab_t {
  using assertion_control_object = lab_t;
  void handle_contract_violation(const contract_violation &, int k = 1) const { local += k; }
};
#elif CASE == 3
struct lab_t {
  using assertion_control_object = lab_t;
  template <class V> void handle_contract_violation(const V &) const { ++local; }
};
#elif CASE == 4
struct result_t { operator std::contracts::violation_handled() const { return {}; } };
struct lab_t {
  using assertion_control_object = lab_t;
  result_t handle_contract_violation(const contract_violation &) const { ++local; return {}; }
};
#elif CASE == 5
struct lab_t {
  using assertion_control_object = lab_t;
  void *query(const void *k, unsigned idx) const { ++local; return k == &key && idx == 0 ? &key : nullptr; }
};
#elif CASE == 6
struct lab_t {
  using assertion_control_object = lab_t;
  void *query(const void *k, auto idx) const { ++local; return k == &key && idx == 0 ? &key : nullptr; }
};
#endif
constexpr lab_t lab{};
void f(int x) pre<lab>(x > 0) {}
void handle_contract_violation(const contract_violation &v) {
#if CASE >= 5
  (void)v.query_control_object(&key, 0);
#endif
}
int main() { f(-1); std::printf("local=%d\n", local); return local != 1; }
