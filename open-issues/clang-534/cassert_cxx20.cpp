// -fcontracts-p3290 below C++26: <version> advertises
// __cpp_lib_assert_can_use_contracts; does <cassert> then integrate?
// Clang: $C/bin/clang++ -std=c++20 $L -fcontracts-p3290 cassert_cxx20.cpp && ./a.out
// GCC:   $G/bin/g++ -std=c++20 -fcontracts-p3290 cassert_cxx20.cpp -Wl,-rpath,$G/lib64 -lstdc++exp && ./a.out
// Expect: FTM defined, and assert(false) reaches the handler (kind 5 = cassert).
#include <version>
#define __STDC_WANT_ASSERT_USES_CONTRACTS__ 1
#include <cassert>
#include <contracts>
#include <cstdio>
void handle_contract_violation(const std::contracts::contract_violation& v) {
  std::fprintf(stderr, "handler: kind=%d\n", (int)v.kind());
}
int main() {
#ifdef __cpp_lib_assert_can_use_contracts
  std::fprintf(stderr, "__cpp_lib_assert_can_use_contracts=%ld\n", (long)__cpp_lib_assert_can_use_contracts);
#else
  std::fprintf(stderr, "__cpp_lib_assert_can_use_contracts undefined\n");
#endif
  int zero = 0;
  assert(zero == 1);
}
