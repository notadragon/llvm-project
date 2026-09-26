// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-494 in this fork's open-issues/): when a postcondition's
// violation handler throws, the already-initialized returned object must be
// destroyed ([except.ctor]/2).  A postcondition with a P3098 capture is
// evaluated from the EmitPendingPostContracts cleanup, which calls
// EmitPostContracts rather than EmitPostContractsWithRetvalCleanup, so the
// returned R is never destroyed.  (A plain postcondition is handled.)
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

R f(int x) post [c = x] (c < 0) { return R(); }

int main() {
  try { R r = f(1); } catch (int) {}
  if (ctor != 1 || dtor != 1)
    __builtin_abort();
}
