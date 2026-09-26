// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3097 -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-494 in this fork's open-issues/): when a postcondition's
// violation handler throws, the already-initialized returned object must be
// destroyed ([except.ctor]/2).  A P3097 interface postcondition that fails in
// the caller-side virtual-call wrapper is evaluated by
// EmitVirtualContractWrapperBody through EmitPostContracts, with no
// returned-object live flag (StartFunction skips it for a thunk), so the
// returned R is never destroyed.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-retval-leak-throwing-post.C,
// an expected pass.

#include <contracts>

static int ctor = 0, dtor = 0;
struct R {
  R() { ++ctor; }
  R(const R &) { ++ctor; }
  ~R() { ++dtor; }
};

void handle_contract_violation(const std::contracts::contract_violation &) {
  throw 7;
}

// Only the interface (Base) postcondition fails; the overrider's passes.
struct Base { virtual R f(const int x) post(x < 0); };
R Base::f(const int) { return R(); }
struct Der : Base { R f(const int x) override post(x > 0); };
R Der::f(const int) { return R(); }
Der d;
Base &rb = d;

int main() {
  try { R r = rb.f(1); } catch (int) {}
  if (ctor != 1 || dtor != 1)
    __builtin_abort();
}
