// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-484 in this fork's open-issues/): a destructor's contracts
// are emitted in every destructor variant, and for a class with a virtual base
// the complete-object destructor calls the base-object one, so destroying one
// complete object evaluates the precondition and the postcondition twice.
// The constructor (control) is evaluated once.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-dtor-contracts-per-variant.C,
// which passes -- GCC evaluates each once.

static int pres = 0, posts = 0, ctor_pres = 0;
bool pre_hit() { ++pres; return true; }
bool post_hit() { ++posts; return true; }
bool ctor_pre_hit() { ++ctor_pres; return true; }

struct V {};
struct S : virtual V {
  S() pre(ctor_pre_hit()) {}
  ~S() pre(pre_hit()) post(post_hit()) {}
};

int main() {
  { S s; }
  if (ctor_pres != 1 || pres != 1 || posts != 1)
    __builtin_abort();
}
