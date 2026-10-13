// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.static.cast.enum.outside.range:observe \
// RUN:   %libcxx_flags -o %t && %t 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-731 in this fork's open-issues/).  GCC has it fixed
// (GCC-709; its p3100-enum-cast-signed-range.C covers this case).
//
// An unsigned source whose value only wraps into a signed enumeration range
// is not caught by the enumeration-range check: 4294967295u is compared as -1,
// inside [-2, 1].

#include <contracts>
#include <cstdio>
void handle_contract_violation(const std::contracts::contract_violation &) {
  std::printf("VIOL\n");
}
enum N { n1 = -1, n2 = 1 }; // values [-2, 1]
__attribute__((noinline)) int cast_it(unsigned v) { return static_cast<N>(v); }
int main() {
  std::printf("RESULT=%d\n", cast_it(4294967295u));
  return 0;
}
// CHECK: VIOL
// CHECK: RESULT=0

// REQUIRES: contracts-libcxx, native
