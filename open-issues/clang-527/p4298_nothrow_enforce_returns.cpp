// handle_enforced_contract_violation(std::nothrow, ...) with -fcontracts-p4298
// reports noexcept_enforce.  When the handler returns normally, the call must
// still terminate (it is [[noreturn]]); here it must never reach "after".
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3290 -fcontracts-p4298 -O0 p4298_nothrow_enforce_returns.cpp && ./a.out
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3290 -fcontracts-p4298 p4298_nothrow_enforce_returns.cpp -Wl,-rpath,$G/lib64 -lstdc++exp && ./a.out
#include <contracts>
#include <cstdio>
#include <new>
void handle_contract_violation(const std::contracts::contract_violation& v) {
  std::fprintf(stderr, "handler: semantic=%d\n", (int)v.semantic());
}
__attribute__((noinline)) void g() {
  std::contracts::handle_enforced_contract_violation(std::nothrow, "manual");
}
int main() {
  g();
  std::fprintf(stderr, "after: BUG, [[noreturn]] function returned\n");
  return 0;
}
