// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe \
// RUN:   %libcxx_flags -o %t
// RUN: %t addr 2>&1 | FileCheck %s --check-prefix=ADDR
// RUN: not --crash %t rd_arr 2>&1 | FileCheck %s --check-prefix=RD_ARR
// RUN: not --crash %t rd_star 2>&1 | FileCheck %s --check-prefix=RD_STAR
// RUN: not --crash %t rd_parr 2>&1 | FileCheck %s --check-prefix=RD_PARR

// P3100: one null dereference is reported once under "observe" when a member
// subobject at offset 0 is used through a null object pointer: the member
// access checks the object pointer, and the use of the member -- a reference
// bound to it, a member function called on it (directly, through a pointer
// to member function, or on a member array's first element), a read of an
// element of a member array -- does not check the member's address again,
// which is null too when the offset is 0, as a load or store of p->m does
// not.  (Regression test for CLANG-742, which reported each twice.)

#include <contracts>
#include <cstdio>
#include <cstring>
namespace cs = std::contracts;
void handle_contract_violation(const cs::contract_violation &v) {
  if (v.kind() == cs::assertion_kind::implicit)
    std::printf("VIOL [%s]\n", v.comment());
}
struct I {
  int m;
  __attribute__((noinline)) int f() { return 7; }
};
struct S {
  int arr[4];
  I s;
};
struct T {
  I s;
  int n;
};
struct A {
  I arr[2];
};
__attribute__((noinline)) int &ref_m(T *p) { return p->s.m; }
__attribute__((noinline)) I &ref_s(T *p) { return p->s; }
__attribute__((noinline)) int &ref_pm(T *p, I T::*ps) { return (p->*ps).m; }
__attribute__((noinline)) int &ref_parr(S *p, int (S::*pa)[4]) {
  return (p->*pa)[0];
}
__attribute__((noinline)) int call_s(T *p) { return p->s.f(); }
__attribute__((noinline)) int call_ps(T *p, I T::*ps) { return (p->*ps).f(); }
__attribute__((noinline)) int call_star(T *p) { return (*p).s.f(); }
__attribute__((noinline)) int call_pmf(T *p, int (I::*pmf)()) {
  return (p->s.*pmf)();
}
__attribute__((noinline)) int call_arr(A *p) { return p->arr->f(); }
__attribute__((noinline)) int rd_arr(S *p) { return p->arr[0]; }
__attribute__((noinline)) int rd_star(S *p) { return (*p).arr[0]; }
__attribute__((noinline)) int rd_parr(S *p, int (S::*pa)[4]) {
  return (p->*pa)[0];
}
int main(int argc, char **argv) {
  std::setvbuf(stdout, nullptr, _IONBF, 0);
  const char *c = argc > 1 ? argv[1] : "";
  if (!std::strcmp(c, "addr")) {
    std::printf("ref_m\n");
    (void)&ref_m(nullptr);
    std::printf("ref_s\n");
    (void)&ref_s(nullptr);
    std::printf("ref_pm\n");
    (void)&ref_pm(nullptr, &T::s);
    std::printf("ref_parr\n");
    (void)&ref_parr(nullptr, &S::arr);
    std::printf("call_s\n");
    call_s(nullptr);
    std::printf("call_ps\n");
    call_ps(nullptr, &T::s);
    std::printf("call_star\n");
    call_star(nullptr);
    std::printf("call_pmf\n");
    call_pmf(nullptr, &I::f);
    std::printf("call_arr\n");
    call_arr(nullptr);
    std::printf("done\n");
  }
  if (!std::strcmp(c, "rd_arr"))
    rd_arr(nullptr);
  if (!std::strcmp(c, "rd_star"))
    rd_star(nullptr);
  if (!std::strcmp(c, "rd_parr"))
    rd_parr(nullptr, &S::arr);
  return 0;
}
// ADDR: ref_m
// ADDR-NEXT: VIOL [null pointer dereference]
// ADDR-NEXT: ref_s
// ADDR-NEXT: VIOL [null pointer dereference]
// ADDR-NEXT: ref_pm
// ADDR-NEXT: VIOL [null pointer dereference]
// ADDR-NEXT: ref_parr
// ADDR-NEXT: VIOL [null pointer dereference]
// ADDR-NEXT: call_s
// ADDR-NEXT: VIOL [null pointer dereference]
// ADDR-NEXT: call_ps
// ADDR-NEXT: VIOL [null pointer dereference]
// ADDR-NEXT: call_star
// ADDR-NEXT: VIOL [null pointer dereference]
// ADDR-NEXT: call_pmf
// ADDR-NEXT: VIOL [null pointer dereference]
// ADDR-NEXT: call_arr
// ADDR-NEXT: VIOL [null pointer dereference]
// ADDR-NEXT: done
// RD_ARR: VIOL [null pointer dereference]
// RD_ARR-NOT: VIOL
// RD_STAR: VIOL [null pointer dereference]
// RD_STAR-NOT: VIOL
// RD_PARR: VIOL [null pointer dereference]
// RD_PARR-NOT: VIOL
