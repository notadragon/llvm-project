// Under -fsanitize-semantic=memory:noexcept_observe, a use-of-uninitialized
// value detected by an MSan *interceptor* (here write(2)) rather than by
// instrumented code.  The routing in PrintWarningWithOrigin assumes the
// codegen entry point decides continue-vs-terminate, but for interceptors the
// caller is CHECK_UNPOISONED, which applies MSAN_OPTIONS halt_on_error and
// prints its own "Uninitialized bytes in ..." line first.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
//          -fsanitize=memory -fsanitize-semantic=memory:noexcept_observe \
//          msan_observe_interceptor.cpp && ./a.out ; MSAN_OPTIONS=halt_on_error=1 ./a.out
// (Clang only: GCC has no MSan.)
// Expected (observe): handler runs, nothing else printed, "survived" --
// under any MSAN_OPTIONS (ASan/UBSan/TSan routing ignores halt_on_error).
// The same halt_on_error dependence shows with the instrumented-code trigger
// of clang/test/Contracts/Runnable/p3100-msan-route-observe.cpp.
#include <contracts>
#include <cstdio>
#include <unistd.h>
void handle_contract_violation(const std::contracts::contract_violation& v) {
  std::fprintf(stderr, "handler kind=%d semantic=%d\n", (int)v.kind(), (int)v.semantic());
}
int main() {
  char buf[4];
  (void)!write(2, buf, sizeof buf);   // interceptor-detected UMR
  std::fprintf(stderr, "\nsurvived\n");
  return 0;
}
