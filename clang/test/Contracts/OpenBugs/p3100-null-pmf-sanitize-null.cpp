// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 -w \
// RUN:   -fsanitize=null \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:noexcept_observe \
// RUN:   %libcxx_flags -o %t
// RUN: %t | FileCheck %s
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 -w -O2 \
// RUN:   -fsanitize=null \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:noexcept_observe \
// RUN:   %libcxx_flags -o %t2
// RUN: %t2 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-790 in this fork's open-issues/; DECISIONS.md E111).
//
// A call through a pointer to member function of a polymorphic class
// through a null pointer, `(vp->*p)()`, or on a member subobject of the
// object it points to, `(hp->m.*p)()`, takes the leaf of its P3100 null
// check from the pointer's virtual bit, so the check is made after the
// pointer to member function is evaluated (DECISIONS.md E102 (a)); the
// -fsanitize=null check of the same pointer stays where it was, before.
// With both, routed to the handler, the one null dereference is reported
// twice, where a P3100 check and the sanitizer's at the same place report
// it once (p3100-precedence-null.cpp).  A virtual call on the member and a
// read of it, the controls, are reported once.  When each is reported
// once, this XFAIL becomes an XPASS.
// (GCC mirror owed: gnu_gcc reports the same forms twice, GCC-852.)

#include <contracts>
#include <csetjmp>
#include <csignal>
#include <cstdio>
namespace cs = std::contracts;

static int reports;
void handle_contract_violation(const cs::contract_violation &) { ++reports; }

static sigjmp_buf env;
static void on_segv(int) { siglongjmp(env, 1); }

#define NI __attribute__((noinline))
struct V {
  virtual void h() {}
  void nv() {}
  int v;
};
typedef void (V::*VPM)();
struct H { int x; V m; };
NI void ptr(V *vp, VPM p) { (vp->*p)(); }
NI void mem(H *hp, VPM p) { (hp->m.*p)(); }
NI void call(H *hp) { hp->m.h(); }
NI int rd(H *hp) { return hp->m.v; }

#define COUNT(name, ...)                                                       \
  do {                                                                         \
    int before = reports;                                                      \
    if (!sigsetjmp(env, 1)) {                                                  \
      __VA_ARGS__;                                                             \
    }                                                                          \
    std::printf(name " %d\n", reports - before);                               \
  } while (0)

int main() {
  std::signal(SIGSEGV, on_segv);
  int *volatile nv = nullptr;
  V *vp = reinterpret_cast<V *>(nv);
  H *hp = reinterpret_cast<H *>(nv);
  COUNT("ptrv", ptr(vp, &V::h));
  COUNT("memv", mem(hp, &V::h));
  COUNT("memnv", mem(hp, &V::nv));
  COUNT("call", call(hp));
  COUNT("rd", rd(hp));
  return 0;
}

// CHECK: ptrv 1
// CHECK-NEXT: memv 1
// CHECK-NEXT: memnv 1
// CHECK-NEXT: call 1
// CHECK-NEXT: rd 1
