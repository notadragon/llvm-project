// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
// RUN:   -fcontracts-allow-assume -fsanitize=address,pointer-compare \
// RUN:   -fsanitize-semantic=address:assume,pointer-compare:noexcept_observe \
// RUN:   %libcxx_flags -o %t && not %t 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-619).  GCC has it too (GCC-623; mirror
// gcc/testsuite/g++.dg/asan/open-bug-guardrail-pointer-compare.C).
//
// The runtime guardrail in __asan_set_error_report_callback reads only the
// address check's routing descriptor.  With the address check at assume (no
// descriptor) and pointer-compare routed, a stock callback registers
// silently although pointer-compare reports go to the contract-violation
// handler; Runnable/p3100-asan-guardrail-report-callback-quick.cpp is the
// address-routed case, which is refused.

extern "C" void __asan_set_error_report_callback(void (*)(const char *));

static void my_cb(const char *) {}

int main() {
  __asan_set_error_report_callback(my_cb);
  return 0;
}

// CHECK: stock error-report callbacks are disabled under contract routing
