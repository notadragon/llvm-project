// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3097 -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-484 in this fork's open-issues/): a destructor's contracts
// are emitted in every destructor variant, and the deleting destructor calls
// the complete one, so `delete p' through a virtual destructor evaluates the
// precondition and the postcondition twice -- the second postcondition after
// operator delete has run.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-dtor-contracts-per-variant.C,
// which passes -- GCC evaluates each once.

static int pres = 0, posts = 0;
bool pre_hit() { ++pres; return true; }
bool post_hit() { ++posts; return true; }

struct S {
  virtual ~S() pre(pre_hit()) post(post_hit()) {}
};

int main() {
  S *p = new S;
  delete p;
  if (pres != 1 || posts != 1)
    __builtin_abort();
}
