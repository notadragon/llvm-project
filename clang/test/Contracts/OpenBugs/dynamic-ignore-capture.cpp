// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3098 -fcontract-configuration-file=%S/dynamic-ignore-capture.json %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-548 in this fork's open-issues/; GCC has it too): a P3595
// dynamic selector that returns `ignore' must make the postcondition a single
// evaluation with no effect (D3098R3 [basic.contract.eval]), so its capture
// initializer must not run.  It runs anyway.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-dynamic-ignore-capture.C

#include <contracts>

using std::contracts::evaluation_semantic;

static int inits = 0;
struct G {
  G() { ++inits; }
  G(const G &) { ++inits; }
};

evaluation_semantic sel() { return evaluation_semantic::ignore; }

int f(int i) post [g = G()] (false) { return i; }

int main() {
  f(1);
  if (inits != 0)
    __builtin_abort();
}
