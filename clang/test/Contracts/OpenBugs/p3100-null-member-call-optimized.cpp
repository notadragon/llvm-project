// RUN: %clangxx -O2 -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 -fcontract-configuration-file=%S/p3100-null.json %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-565 in this fork's open-issues/): for a non-virtual member
// call the P3100 null-dereference guard is emitted inside the callee, on
// `this', while the caller passes `this' as `nonnull', so at -O2 the
// optimizer deletes the guard: `np->f()' returns with no handler call and
// `np->g()' (which reads a member) faults.  At -O0, or with
// -fno-delete-null-pointer-checks, both are caught.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-p3100-null-shapes.C
// in the gnu_gcc fork, an expected pass (GCC checks every shape).

#include <contracts>
#include <csetjmp>

static std::jmp_buf env;
static int caught = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++caught;
  std::longjmp(env, 1); // do not continue into the faulting access
}

struct S {
  int a;
  int b;
  int arr[4];
  void f() {}
  virtual void v() {}
  int g() { return b; }
};
S *volatile np = nullptr;
__attribute__((noinline)) int mcall() {
  np->f();
  return 0;
}
__attribute__((noinline)) int mcall_reads() { return np->g(); }

int main() {
  if (setjmp(env) == 0)
    mcall();
  if (setjmp(env) == 0)
    mcall_reads();
  if (caught != 2)
    __builtin_abort();
}
