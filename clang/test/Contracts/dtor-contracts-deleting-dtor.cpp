// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3097 -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t

// Each assertion is evaluated once for a virtual destructor's contracts on
// `delete p' (the deleting variant calls the complete one); under
// -fcontracts-p3097 this also has no interface check yet (CLANG-606): only the
// variant that runs the user-written body evaluates the contracts.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/dtor-contracts-per-variant.C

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
