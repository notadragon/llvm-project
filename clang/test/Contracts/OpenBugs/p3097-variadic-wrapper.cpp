// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3097 -fcontract-evaluation-semantic=enforce %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-546 in this fork's open-issues/): the
// P3097 virtual-call wrapper of a C-variadic virtual function forwards only
// the named parameters, so the final overrider reads garbage for the `...'
// arguments.  Per DECISIONS.md K12 Clang is to check such a call at the call
// site.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p3097-variadic-wrapper.C,
// which passes.

#include <cstdarg>

struct B {
  virtual int sum(int n, ...) pre(n >= 0);
};

int B::sum(int n, ...) {
  va_list ap;
  va_start(ap, n);
  int s = 0;
  for (int i = 0; i < n; ++i)
    s += va_arg(ap, int);
  va_end(ap);
  return s;
}

struct D : B {
  int sum(int n, ...) override {
    va_list ap;
    va_start(ap, n);
    int s = 100;
    for (int i = 0; i < n; ++i)
      s += va_arg(ap, int);
    va_end(ap);
    return s;
  }
};

[[gnu::noinline]] int call(B &r) { return r.sum(3, 1, 2, 3); }

int main() {
  B b;
  D d;
  if (call(b) != 6 || call(d) != 106)
    __builtin_abort();
}
