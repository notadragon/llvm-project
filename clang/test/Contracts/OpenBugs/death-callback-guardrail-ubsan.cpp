// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
// RUN:   -fsanitize=undefined -fsanitize-semantic=undefined:noexcept_enforce \
// RUN:   %libcxx_flags -o %t && not %t 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-33 in this fork's open-issues/; GCC has it too): the
// runtime guardrail that refuses __sanitizer_set_death_callback under contract
// routing reads only the ASan routing descriptor, so with UBSan checks routed
// to the contract-violation handler the callback is installed silently (and
// runs on the enforce terminate path).  The setter must die with the
// guardrail message instead, as it does under ASan routing.
//
// Mirror: gcc/testsuite/g++.dg/ubsan/open-bug-death-callback-guardrail-ubsan.C

#include <cstdio>

extern "C" void __sanitizer_set_death_callback(void (*)(void));

static void cb() {}

int main() {
  // Routing is active, so this call must not return: it reports and Die()s.
  __sanitizer_set_death_callback(cb);
  std::printf("callback installed\n");
  return 0;
}

// CHECK: stock death callbacks are disabled under contract routing
// CHECK-NOT: callback installed
