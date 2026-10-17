// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:noexcept_observe \
// RUN:   %libcxx_flags -o %t.all
// RUN: %t.all | FileCheck %s --check-prefix=ALL
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w -O2 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:noexcept_observe \
// RUN:   %libcxx_flags -o %t.all2
// RUN: %t.all2 | FileCheck %s --check-prefix=ALL
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.indirection:noexcept_observe \
// RUN:   %libcxx_flags -o %t.ind
// RUN: %t.ind | FileCheck %s --check-prefix=IND
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w -O2 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.indirection:noexcept_observe \
// RUN:   %libcxx_flags -o %t.ind2
// RUN: %t.ind2 | FileCheck %s --check-prefix=IND
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.access:noexcept_observe \
// RUN:   %libcxx_flags -o %t.acc
// RUN: %t.acc | FileCheck %s --check-prefix=ACC
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w -O2 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.access:noexcept_observe \
// RUN:   %libcxx_flags -o %t.acc2
// RUN: %t.acc2 | FileCheck %s --check-prefix=ACC
// XFAIL: *

// OPEN BUG (CLANG-788 in this fork's open-issues/).
//
// A call through a pointer to a virtual member function on a member
// subobject of the object a null pointer points to -- `(hp->m.*p)()`,
// `(hp->arr[1].*p)()`, `((hp->*pm).*p)()`, `((*hp).m.*p)()` -- reads the
// vtable pointer through the null pointer, but the null check is the
// member access's, made before the pointer to member function is
// evaluated, under .indirection.  When fixed, this XFAIL becomes an XPASS.
//
// P3100: such a call through a virtual pointer to member function is
// reported once under .access, as one on `*vp` is (DECISIONS.md E102 (a),
// Runnable/p3100-null-virtual-pmf.cpp); through a non-virtual one once
// under .indirection.  A non-null pointer is not reported.
// (GCC mirror owed: gnu_gcc reports the virtual forms under .indirection
// too, GCC-846.)

#include <contracts>
#include <csetjmp>
#include <csignal>
#include <cstdio>
namespace cs = std::contracts;

static int reports;
void handle_contract_violation(const cs::contract_violation &v) {
  if (v.kind() == cs::assertion_kind::implicit)
    ++reports;
}

static sigjmp_buf env;
static void on_segv(int) { siglongjmp(env, 1); }

#define NI __attribute__((noinline))
struct V {
  virtual void h() {}
  void nv() {}
  int v;
};
struct H { int x; V m; V arr[2]; };
typedef void (V::*VPM)();
NI void mem(H *hp, VPM p) { (hp->m.*p)(); }
NI void memarr(H *hp, VPM p) { (hp->arr[1].*p)(); }
NI void memptr(H *hp, V H::*pm, VPM p) { ((hp->*pm).*p)(); }
NI void dmem(H *hp, VPM p) { ((*hp).m.*p)(); }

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
  H *hp = reinterpret_cast<H *>(nv);
  H h;
  COUNT("memv", mem(hp, &V::h));
  COUNT("memnv", mem(hp, &V::nv));
  COUNT("memarrv", memarr(hp, &V::h));
  COUNT("memarrnv", memarr(hp, &V::nv));
  COUNT("memptrv", memptr(hp, &H::m, &V::h));
  COUNT("memptrnv", memptr(hp, &H::m, &V::nv));
  COUNT("dmemv", dmem(hp, &V::h));
  COUNT("dmemnv", dmem(hp, &V::nv));
  COUNT("nonnull", mem(&h, &V::h); mem(&h, &V::nv); memarr(&h, &V::h);
        memarr(&h, &V::nv); memptr(&h, &H::m, &V::h);
        memptr(&h, &H::m, &V::nv); dmem(&h, &V::h); dmem(&h, &V::nv));
  return 0;
}

// ALL: memv 1
// ALL-NEXT: memnv 1
// ALL-NEXT: memarrv 1
// ALL-NEXT: memarrnv 1
// ALL-NEXT: memptrv 1
// ALL-NEXT: memptrnv 1
// ALL-NEXT: dmemv 1
// ALL-NEXT: dmemnv 1
// ALL-NEXT: nonnull 0

// IND: memv 0
// IND-NEXT: memnv 1
// IND-NEXT: memarrv 0
// IND-NEXT: memarrnv 1
// IND-NEXT: memptrv 0
// IND-NEXT: memptrnv 1
// IND-NEXT: dmemv 0
// IND-NEXT: dmemnv 1
// IND-NEXT: nonnull 0

// ACC: memv 1
// ACC-NEXT: memnv 0
// ACC-NEXT: memarrv 1
// ACC-NEXT: memarrnv 0
// ACC-NEXT: memptrv 1
// ACC-NEXT: memptrnv 0
// ACC-NEXT: dmemv 1
// ACC-NEXT: dmemnv 0
// ACC-NEXT: nonnull 0
