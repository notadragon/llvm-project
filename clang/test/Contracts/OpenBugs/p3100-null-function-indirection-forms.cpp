// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.indirection:observe \
// RUN:   %libcxx_flags -o %t
// RUN: %t | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-757 in this fork's open-issues/).
//
// A call or reference binding through a null pointer to function is checked
// under ub:expr.unary.dereference.nullptr.indirection when the glvalue is
// `*fp` through parentheses and no-op casts (CLANG-755), but not through a
// conditional or comma expression yielding `*fp` (`(b ? *fp : *gp)()`,
// `((void)0, *fp)()`, `F &r = b ? *fp : *gp`, `F &r = ((void)0, *fp)`), nor
// through `reinterpret_cast<F &>(*gp)`, bound or called: the guard strips
// only no-op casts.  A reference bound to a conditional `b ? *p : *q` for
// objects is reported.  Expected: one report each.  The handler throws,
// which skips the call; with no report the null call faults, caught as
// SIGSEGV and resumed with siglongjmp, so one run counts every form.
// (GCC mirror: the same forms in
// g++.dg/contracts/cpp26/p3100-null-function-indirection.h, reported there
// since GCC-800.)

#include <contracts>
#include <csetjmp>
#include <csignal>
#include <cstdio>
namespace cs = std::contracts;

static int reports;
struct Reported {};
void handle_contract_violation(const cs::contract_violation &v) {
  if (v.kind() == cs::assertion_kind::implicit)
    ++reports;
  throw Reported{};
}

static sigjmp_buf env;
static void on_segv(int) { siglongjmp(env, 1); }

using F = int();
using G = long();
int fn() { return 7; }

#define NI __attribute__((noinline))
NI int call_cond(F *fp, F *gp, bool b) { return (b ? *fp : *gp)(); }
NI int call_comma(F *fp) { return ((void)0, *fp)(); }
NI int bind_cond(F *fp, F *gp, bool b) {
  F &r = b ? *fp : *gp;
  return &r != nullptr;
}
NI int bind_comma(F *fp) {
  F &r = ((void)0, *fp);
  return &r != nullptr;
}
NI int bind_rcast(G *gp) {
  F &r = reinterpret_cast<F &>(*gp);
  return &r != nullptr;
}
NI int call_rcast(G *gp) { return reinterpret_cast<F &>(*gp)(); }

#define COUNT(name, ...)                                                       \
  do {                                                                         \
    int before = reports;                                                      \
    if (!sigsetjmp(env, 1)) {                                                  \
      try {                                                                    \
        __VA_ARGS__;                                                           \
      } catch (Reported &) {                                                   \
      }                                                                        \
    }                                                                          \
    std::printf(name " %d\n", reports - before);                               \
  } while (0)

int main() {
  std::signal(SIGSEGV, on_segv);
  F *volatile vfp = nullptr;
  F *fp = vfp;
  F *nfp = fn;
  G *gp = reinterpret_cast<G *>(fp);
  COUNT("call_cond", call_cond(nfp, fp, false));
  COUNT("call_comma", call_comma(fp));
  COUNT("bind_cond", bind_cond(nfp, fp, false));
  COUNT("bind_comma", bind_comma(fp));
  COUNT("bind_rcast", bind_rcast(gp));
  COUNT("call_rcast", call_rcast(gp));
  return 0;
}

// CHECK: call_cond 1
// CHECK-NEXT: call_comma 1
// CHECK-NEXT: bind_cond 1
// CHECK-NEXT: bind_comma 1
// CHECK-NEXT: bind_rcast 1
// CHECK-NEXT: call_rcast 1
