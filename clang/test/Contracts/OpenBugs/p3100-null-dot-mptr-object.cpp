// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.access:observe \
// RUN:   %libcxx_flags -o %t.access
// RUN: %t.access star_read 2>&1 | FileCheck %s --check-prefix=CAUGHT
// RUN: %t.access sub_read 2>&1 | FileCheck %s --check-prefix=CAUGHT
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.indirection:observe \
// RUN:   %libcxx_flags -o %t.indir
// RUN: %t.indir star_addr 2>&1 | FileCheck %s --check-prefix=CAUGHT
// RUN: %t.indir sub_addr 2>&1 | FileCheck %s --check-prefix=CAUGHT
// XFAIL: *

// OPEN BUG (CLANG-743 in this fork's open-issues/).  GCC catches all four
// (gnu_gcc's install of 2026-10-13).
//
// The object expression of a `.*` access, (*q).*pm or q[i].*pm, is not
// checked for null: only the member's address q + pm is, which is not null
// for a null `q` and a member at a nonzero offset.  (*q).m and q[i].m check
// `q`, and so does q->*pm.

#include <contracts>
#include <cstdio>
#include <cstdlib>
#include <cstring>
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
  int n;
};
__attribute__((noinline)) int star_read(S *q, int S::*pm) { return (*q).*pm; }
__attribute__((noinline)) int sub_read(S *q, int i, int S::*pm) {
  return q[i].*pm;
}
__attribute__((noinline)) int *star_addr(S *q, int S::*pm) {
  return &((*q).*pm);
}
__attribute__((noinline)) int *sub_addr(S *q, int i, int S::*pm) {
  return &(q[i].*pm);
}
int main(int argc, char **argv) {
  const char *c = argc > 1 ? argv[1] : "";
  int r = 0;
  void *a = nullptr;
  if (!std::strcmp(c, "star_read"))
    r = star_read(nullptr, &S::n);
  if (!std::strcmp(c, "sub_read"))
    r = sub_read(nullptr, 0, &S::n);
  if (!std::strcmp(c, "star_addr"))
    a = star_addr(nullptr, &S::n);
  if (!std::strcmp(c, "sub_addr"))
    a = sub_addr(nullptr, 0, &S::n);
  std::printf("missed %d %p\n", r, a);
  return 0;
}
// CAUGHT: VIOL [null pointer dereference]
// CAUGHT-NOT: missed

// REQUIRES: contracts-libcxx, native
