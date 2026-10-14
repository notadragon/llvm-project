// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.access:observe \
// RUN:   %libcxx_flags -o %t && %t 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-741 in this fork's open-issues/).  GCC has it fixed
// (GCC-788; its p3100-null-split-mptr-access.C covers this case).
//
// A read (p->*pa)[i] of an element of an array member is followed by a load,
// so the null check of `p` is the .access leaf of
// ub:expr.unary.dereference.nullptr, as for p->arr[i]; Clang checks `p` only
// under .indirection, and under .access only the element's address, which
// is not null for a null `p` and a member array at a nonzero offset.

#include <contracts>
#include <cstdio>
#include <cstdlib>
namespace cs = std::contracts;
void handle_contract_violation(const cs::contract_violation &v) {
  if (v.kind() != cs::assertion_kind::implicit)
    return;
  std::printf("VIOL [%s]\n", v.comment());
  std::fflush(stdout);
  std::_Exit(0);
}
struct S {
  int m;
  int arr[4];
};
__attribute__((noinline)) int read(S *p, int (S::*pa)[4], int i) {
  return (p->*pa)[i];
}
int main() {
  S s = {1, {2, 3, 4, 5}};
  int r = read(&s, &S::arr, 1);
  std::printf("clean r=%d\n", r);
  std::fflush(stdout);
  r = read(nullptr, &S::arr, 1);
  std::printf("missed r=%d\n", r);
  return 0;
}
// CHECK: clean r=3
// CHECK-NEXT: VIOL [null pointer dereference]
// CHECK-NOT: missed

// REQUIRES: contracts-libcxx, native
