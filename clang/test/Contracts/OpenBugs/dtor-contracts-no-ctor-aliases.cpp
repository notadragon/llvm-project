// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe -Xclang -mno-constructor-aliases %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-484 in this fork's open-issues/): a destructor's contracts
// are emitted in every destructor variant.  Without constructor aliases the
// complete-object destructor of even a plain class is a call to the
// base-object one, so both evaluate the precondition and the postcondition.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-dtor-contracts-per-variant.C,
// which passes -- GCC evaluates each once.

static int pres = 0, posts = 0;
bool pre_hit() { ++pres; return true; }
bool post_hit() { ++posts; return true; }

struct S {
  ~S() pre(pre_hit()) post(post_hit()) {}
};

int main() {
  { S s; }
  if (pres != 1 || posts != 1)
    __builtin_abort();
}
