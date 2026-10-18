// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 -w \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:noexcept_observe \
// RUN:   %libcxx_flags -o %t.all0
// RUN: %t.all0 | FileCheck %s --check-prefix=ALL
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 -w -O2 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:noexcept_observe \
// RUN:   %libcxx_flags -o %t.all2
// RUN: %t.all2 | FileCheck %s --check-prefix=ALL
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 -w \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.indirection:noexcept_observe \
// RUN:   %libcxx_flags -o %t.ind0
// RUN: %t.ind0 | FileCheck %s --check-prefix=IND
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 -w -O2 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.indirection:noexcept_observe \
// RUN:   %libcxx_flags -o %t.ind2
// RUN: %t.ind2 | FileCheck %s --check-prefix=IND
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 -w \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.access:noexcept_observe \
// RUN:   %libcxx_flags -o %t.acc0
// RUN: %t.acc0 | FileCheck %s --check-prefix=ACC
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 -w -O2 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.access:noexcept_observe \
// RUN:   %libcxx_flags -o %t.acc2
// RUN: %t.acc2 | FileCheck %s --check-prefix=ACC
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 -w \
// RUN:   -fsanitize=null -fsanitize-semantic=null:noexcept_observe \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:noexcept_observe \
// RUN:   %libcxx_flags -o %t.san0
// RUN: %t.san0 | FileCheck %s --check-prefix=SAN
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 -w -O2 \
// RUN:   -fsanitize=null -fsanitize-semantic=null:noexcept_observe \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:noexcept_observe \
// RUN:   %libcxx_flags -o %t.san2
// RUN: %t.san2 | FileCheck %s --check-prefix=SAN
// XFAIL: *

// OPEN BUG (CLANG-802 in this fork's open-issues/).  A downcast of `*p`
// to a reference with the base at a nonzero offset in the derived class:
// the use's null check tests the derived object's address, not null, so
// nothing is reported.  When each form is reported, this XFAIL becomes an
// XPASS.
//
// P3100: a downcast of `*p` to a reference, `p` null, is checked by the
// use of the downcast object -- a read of its member (.access), a
// reference bound to it, a non-virtual member call on it (.indirection)
// -- on p itself, also where the base is at a nonzero offset in the
// derived class, so that the derived object's address is not null
// (CLANG-802: nothing was reported there).  Polymorphic (`V` after the
// polymorphic `X` in `D2`) and not (`S` after `Y` in `DS2`); the controls
// at offset zero.  With -fsanitize=null routed too, each at a nonzero
// offset once: the sanitizer's null check of the downcast (stock) tests
// the derived object's address, not null.  (At offset zero, twice:
// CLANG-796, accepted under DECISIONS.md E120, pinned in
// p3100-null-downcast-ref-sanitize-null.cpp.)  A fault after the report
// is caught as SIGSEGV and resumed with siglongjmp.
// (GCC mirror owed: gnu_gcc reports the reads once but neither the
// binding nor the call, and with -fsanitize=null the reads three times,
// the binding and the call twice.)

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
  int v;
};
struct X {
  virtual void x() {}
  long pad;
};
struct D2 : X, V {
  int d;
  void dn() {}
};
struct S { int s; };
struct Y { long y; };
struct DS2 : Y, S {
  int t;
  void tn() {}
};
struct D : V { int d; };
NI int drd(V *vp) { return static_cast<D2 &>(*vp).d; }
NI D2 &dbind(V *vp) { return static_cast<D2 &>(*vp); }
NI void dcall(V *vp) { static_cast<D2 &>(*vp).dn(); }
NI int srd(S *sp) { return static_cast<DS2 &>(*sp).t; }
NI DS2 &sbind(S *sp) { return static_cast<DS2 &>(*sp); }
NI void scall(S *sp) { static_cast<DS2 &>(*sp).tn(); }
NI int drd0(V *vp) { return static_cast<D &>(*vp).d; }
NI D &dbind0(V *vp) { return static_cast<D &>(*vp); }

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
  S *sp = reinterpret_cast<S *>(nv);
  D2 d2;
  DS2 ds2{};
  COUNT("drd", drd(vp));
  COUNT("dbind", dbind(vp));
  COUNT("dcall", dcall(vp));
  COUNT("srd", srd(sp));
  COUNT("sbind", sbind(sp));
  COUNT("scall", scall(sp));
  COUNT("drd0", drd0(vp));
  COUNT("dbind0", dbind0(vp));
  COUNT("nonnull", drd(&d2); dbind(&d2); dcall(&d2); srd(&ds2); scall(&ds2));
  return 0;
}

// ALL: drd 1
// ALL-NEXT: dbind 1
// ALL-NEXT: dcall 1
// ALL-NEXT: srd 1
// ALL-NEXT: sbind 1
// ALL-NEXT: scall 1
// ALL-NEXT: drd0 1
// ALL-NEXT: dbind0 1
// ALL-NEXT: nonnull 0

// IND: drd 0
// IND-NEXT: dbind 1
// IND-NEXT: dcall 1
// IND-NEXT: srd 0
// IND-NEXT: sbind 1
// IND-NEXT: scall 1
// IND-NEXT: drd0 0
// IND-NEXT: dbind0 1
// IND-NEXT: nonnull 0

// ACC: drd 1
// ACC-NEXT: dbind 0
// ACC-NEXT: dcall 0
// ACC-NEXT: srd 1
// ACC-NEXT: sbind 0
// ACC-NEXT: scall 0
// ACC-NEXT: drd0 1
// ACC-NEXT: dbind0 0
// ACC-NEXT: nonnull 0

// SAN: drd 1
// SAN-NEXT: dbind 1
// SAN-NEXT: dcall 1
// SAN-NEXT: srd 1
// SAN-NEXT: sbind 1
// SAN-NEXT: scall 1
// SAN-NEXT: drd0 2
// SAN-NEXT: dbind0 2
// SAN-NEXT: nonnull 0
