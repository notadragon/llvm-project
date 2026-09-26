// [version.syn]/[support.limits.general]: __cpp_lib_replaceable_contract_violation_handler
// is defined (202603L if the handler is replaceable, 0 otherwise) in <version>
// and <contracts>.  libstdc++ defines it; libc++ does not define it at all,
// although the handler is replaceable.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts ftm_replaceable_handler.cpp && ./a.out
// GCC:   $G/bin/g++ -std=c++26 -fcontracts ftm_replaceable_handler.cpp -Wl,-rpath,$G/lib64 -lstdc++exp && ./a.out
#include <contracts>
#include <cstdio>
int main() {
#ifdef __cpp_lib_replaceable_contract_violation_handler
  std::printf("__cpp_lib_replaceable_contract_violation_handler=%ld\n",
              (long)__cpp_lib_replaceable_contract_violation_handler);
#else
  std::printf("__cpp_lib_replaceable_contract_violation_handler undefined\n");
#endif
}
