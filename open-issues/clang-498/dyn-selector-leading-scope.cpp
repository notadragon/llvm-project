// P3595 dynamic selector named with a leading "::".  MangleDynamicSelectorName
// (CGContracts.cpp) hand-mangles by splitting on "::", so "::my_sel" becomes
// _ZN06my_selEv (an empty component) instead of _Z6my_selv: link failure.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3850 -fcontract-configuration-file=dyn-selector-leading-scope.json dyn-selector-leading-scope.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3850 -fcontract-configuration-file=dyn-selector-leading-scope.json dyn-selector-leading-scope.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
#include <contracts>
#include <cstdio>
std::contracts::evaluation_semantic my_sel() {
  return std::contracts::evaluation_semantic::observe;
}
void handle_contract_violation(const std::contracts::contract_violation &) {
  std::puts("handled");
}
void f(int x) pre(x > 0) {}
int main() { f(-1); std::puts("continued"); }
