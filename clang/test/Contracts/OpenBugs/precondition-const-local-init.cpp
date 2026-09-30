// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// expected-no-diagnostics

// Mirror of an open GCC bug (GCC-618, no upstream PR found): whether a const
// local is constant-initialized is decided by evaluating its initializer
// with every contract assertion ignored ([expr.const]).  GCC checks the
// contracts during that attempt and rejects both forms below; Clang accepts
// them, and this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-precondition-const-local-init.C

// The precondition reads the caller's parameter, which is not a constant.
constexpr int get_one(const int &value) pre(value != 0) {
  return value / value;
}

constexpr int wrapper(int divisor) {
  const int step = get_one(divisor);
  return step;
}

static_assert(wrapper(8) == 1);

// The precondition is constant and false, but the body divides by zero, so
// the initializer is not constant either way and the violation belongs to
// run time.
constexpr int get_one_b(const int &value) pre(value != 0) {
  return value / value;
}

int runtime_only() {
  const int step = get_one_b(0);
  return step;
}
