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

// OPEN BUG (CLANG-781 in this fork's open-issues/).
//
// A virtual call through a null pointer reads the vtable pointer through
// it but is reported under .indirection, as every member function call;
// DECISIONS.md E102 (a) says .access.  When fixed, this XFAIL becomes an
// XPASS.
//
// P3100: a virtual call through a null pointer reads the vtable pointer
// through it, so it is reported once under .access (DECISIONS.md E102
// (a)): `vp->h()`, `(*vp).h()`, on an element `vp[1]` or `vp[i]` and at
// an offset `vp + 1` or `vp + i` (which check `vp`), a virtual function of
// a polymorphic base at a nonzero offset, on an element of a member array
// `hp->arr[1]` and its first element through `hp->arr->`, and a virtual
// destructor called explicitly.  A call that reads no vtable pointer --
// devirtualized, on a member subobject `hp->m` (whose dynamic type is
// known), through a `final` class or a `final` overrider, qualified, or
// non-virtual -- is reported once under .indirection.  A non-null pointer
// is not reported.
// (CLANG-781: every member function call was .indirection.)  The
// dynamic_cast to a reference is in
// Runnable/p3100-null-dynamic-cast-reference.cpp, a call through a pointer
// to member function in Runnable/p3100-null-virtual-pmf.cpp.
// (GCC mirror owed: gnu_gcc reports the virtual call under .access.)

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
struct P { int p; };
struct W2 { virtual void w2() {} int r; };
struct MW : P, W2 { int z; };
struct H { int x; V m; V arr[2]; };
struct VD { virtual ~VD() {} int d; };
struct F final { virtual void h() {} int f; };
struct D : V { void h() final {} };
NI void vcall(V *vp) { vp->h(); }
NI void vdcall(V *vp) { (*vp).h(); }
NI void vsub(V *vp) { vp[1].h(); }
NI void vsubi(V *vp, int i) { vp[i].h(); }
NI void varith(V *vp) { (vp + 1)->h(); }
NI void varithi(V *vp, int i) { (vp + i)->h(); }
NI void vbase(MW *mp) { mp->w2(); }
NI void vmemarr(H *hp) { hp->arr[1].h(); }
NI void vmemdecay(H *hp) { hp->arr->h(); }
NI void vdtor(VD *dp) { dp->~VD(); }
NI void vmember(H *hp) { hp->m.h(); }
NI void final(F *fp) { fp->h(); }
NI void qual(V *vp) { vp->V::h(); }
NI void dfinal(D *dp) { dp->h(); }
NI void nonvirt(V *vp) { vp->nv(); }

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
  MW *mp = reinterpret_cast<MW *>(nv);
  H *hp = reinterpret_cast<H *>(nv);
  VD *vdp = reinterpret_cast<VD *>(nv);
  F *fp = reinterpret_cast<F *>(nv);
  D *dp = reinterpret_cast<D *>(nv);
  volatile int one = 1;
  V va[2];
  MW m;
  H h;
  F f;
  D d;
  COUNT("vcall", vcall(vp));
  COUNT("vdcall", vdcall(vp));
  COUNT("vsub", vsub(vp));
  COUNT("vsubi", vsubi(vp, one));
  COUNT("varith", varith(vp));
  COUNT("varithi", varithi(vp, one));
  COUNT("vbase", vbase(mp));
  COUNT("vmemarr", vmemarr(hp));
  COUNT("vmemdecay", vmemdecay(hp));
  COUNT("vdtor", vdtor(vdp));
  COUNT("vmember", vmember(hp));
  COUNT("final", final(fp));
  COUNT("qual", qual(vp));
  COUNT("dfinal", dfinal(dp));
  COUNT("nonvirt", nonvirt(vp));
  COUNT("nonnull", vcall(va); vdcall(va); vsub(va); vsubi(va, one);
        varith(va); varithi(va, one); vbase(&m); vmemarr(&h); vmemdecay(&h);
        vmember(&h); final(&f); qual(va); dfinal(&d); nonvirt(va));
  return 0;
}

// ALL: vcall 1
// ALL-NEXT: vdcall 1
// ALL-NEXT: vsub 1
// ALL-NEXT: vsubi 1
// ALL-NEXT: varith 1
// ALL-NEXT: varithi 1
// ALL-NEXT: vbase 1
// ALL-NEXT: vmemarr 1
// ALL-NEXT: vmemdecay 1
// ALL-NEXT: vdtor 1
// ALL-NEXT: vmember 1
// ALL-NEXT: final 1
// ALL-NEXT: qual 1
// ALL-NEXT: dfinal 1
// ALL-NEXT: nonvirt 1
// ALL-NEXT: nonnull 0

// IND: vcall 0
// IND-NEXT: vdcall 0
// IND-NEXT: vsub 0
// IND-NEXT: vsubi 0
// IND-NEXT: varith 0
// IND-NEXT: varithi 0
// IND-NEXT: vbase 0
// IND-NEXT: vmemarr 0
// IND-NEXT: vmemdecay 0
// IND-NEXT: vdtor 0
// IND-NEXT: vmember 1
// IND-NEXT: final 1
// IND-NEXT: qual 1
// IND-NEXT: dfinal 1
// IND-NEXT: nonvirt 1
// IND-NEXT: nonnull 0

// ACC: vcall 1
// ACC-NEXT: vdcall 1
// ACC-NEXT: vsub 1
// ACC-NEXT: vsubi 1
// ACC-NEXT: varith 1
// ACC-NEXT: varithi 1
// ACC-NEXT: vbase 1
// ACC-NEXT: vmemarr 1
// ACC-NEXT: vmemdecay 1
// ACC-NEXT: vdtor 1
// ACC-NEXT: vmember 0
// ACC-NEXT: final 0
// ACC-NEXT: qual 0
// ACC-NEXT: dfinal 0
// ACC-NEXT: nonvirt 0
// ACC-NEXT: nonnull 0
