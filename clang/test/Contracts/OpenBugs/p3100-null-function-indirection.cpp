// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe \
// RUN:   %libcxx_flags -o %t.all
// RUN: %t.all | FileCheck %s --check-prefix=IND
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w -O2 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.indirection:observe \
// RUN:   %libcxx_flags -o %t.ind
// RUN: %t.ind | FileCheck %s --check-prefix=IND
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.access:observe \
// RUN:   %libcxx_flags -o %t.acc
// RUN: %t.acc | FileCheck %s --check-prefix=ACC
// XFAIL: *

// OPEN BUG (CLANG-755 in this fork's open-issues/).
//
// An indirection through a null pointer to function whose result is called,
// `(*fp)()`, or bound to a reference, `F &r = *fp` (a local, a returned
// reference, an argument, through a static_cast), is not checked: the call
// and the reference binding skip the P3100 null check for a glvalue of
// function type.  A reference bound to `*p` for an object pointer is
// reported.  Expected: one report each under
// ub:expr.unary.dereference.nullptr.indirection (D4277R1 lists `*fp` under
// that leaf; a reference bound to `*p` is that leaf's too), none under
// .access alone; a pointer to a function and a function named directly
// report nothing.  The handler throws, which skips the call; with no report
// the null call faults, caught as SIGSEGV and resumed with siglongjmp, so
// one run counts every form.
// (GCC mirror: gnu_gcc reports a reference bound to `*fp`; `(*fp) ()` is
// its GCC-800.)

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
int fn() { return 7; }

#define NI __attribute__((noinline))
NI int call(F *fp) { return (*fp)(); }
NI int call_parens(F *fp) { return (*(fp))(); }
NI int call_twice(F **fpp) { return (**fpp)(); }
template <class T> NI int tcall(T *fp) { return (*fp)(); }
NI int bind(F *fp) {
  F &r = *fp;
  return &r != nullptr;
}
NI F &bind_ret(F *fp) { return *fp; }
NI int take(F &) { return 1; }
NI int bind_arg(F *fp) { return take(*fp); }
NI int bind_cast(F *fp) {
  F &r = static_cast<F &>(*fp);
  return &r != nullptr;
}
// Controls: nothing to report.
NI int call_named() { return (*fn)(); }
NI int bind_named() {
  F &r = fn;
  return r();
}
NI int bind_ref(F &r) {
  F &r2 = r;
  return r2();
}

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
  COUNT("call", call(fp));
  COUNT("call_parens", call_parens(fp));
  COUNT("call_twice", call_twice(&fp));
  COUNT("tcall", tcall(fp));
  COUNT("bind", bind(fp));
  COUNT("bind_ret", (void)&bind_ret(fp));
  COUNT("bind_arg", bind_arg(fp));
  COUNT("bind_cast", bind_cast(fp));
  COUNT("nonnull", call(nfp); call_twice(&nfp); tcall(nfp); bind(nfp);
        bind_arg(nfp); bind_cast(nfp); call_named(); bind_named();
        bind_ref(fn));
  return 0;
}

// IND: call 1
// IND-NEXT: call_parens 1
// IND-NEXT: call_twice 1
// IND-NEXT: tcall 1
// IND-NEXT: bind 1
// IND-NEXT: bind_ret 1
// IND-NEXT: bind_arg 1
// IND-NEXT: bind_cast 1
// IND-NEXT: nonnull 0

// ACC: call 0
// ACC-NEXT: call_parens 0
// ACC-NEXT: call_twice 0
// ACC-NEXT: tcall 0
// ACC-NEXT: bind 0
// ACC-NEXT: bind_ret 0
// ACC-NEXT: bind_arg 0
// ACC-NEXT: bind_cast 0
// ACC-NEXT: nonnull 0
