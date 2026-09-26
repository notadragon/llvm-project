// CLANG-596: a P3595 "C++"-linkage selector named "lib::my_sel" whose
// definition is in an inline namespace lib::v1.  The check references
// _ZN3lib6my_selEv while the definition is _ZN3lib2v16my_selEv: link failure.
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontract-configuration-file=dyn-selector-inline-namespace.json dyn-selector-inline-namespace.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontract-configuration-file=dyn-selector-inline-namespace.json dyn-selector-inline-namespace.cpp -o a && ./a
// Expected: links, prints "handled" then "continued" (as with "lib::v1::my_sel").
#include <contracts>
#include <cstdio>
namespace lib {
inline namespace v1 {
std::contracts::evaluation_semantic my_sel() {
  return std::contracts::evaluation_semantic::observe;
}
}
}
void handle_contract_violation(const std::contracts::contract_violation &) {
  std::puts("handled");
}
void f(int x) pre(x > 0) {}
int main() { f(-1); std::puts("continued"); }
