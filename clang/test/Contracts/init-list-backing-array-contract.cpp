// RUN: %clangxx -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce %libcxx_flags -S -emit-llvm -o /dev/null -Xclang -verify %s
// RUN: %clangxx -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -S -emit-llvm -o /dev/null -Xclang -verify %s
// RUN: %clangxx -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -O2 %libcxx_flags -S -emit-llvm -o /dev/null -Xclang -verify %s
// RUN: %clangxx -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -O2 %libcxx_flags -S -emit-llvm -o /dev/null -Xclang -verify %s
// REQUIRES: contracts-libcxx
// expected-no-diagnostics

// A precondition that is not constant (it reads a member of an object that is
// not usable in constant expressions), on a constexpr member function called to
// initialize a std::initializer_list's backing array.  The list is an
// automatic, non-constexpr variable, so the backing array's initializer is not
// manifestly constant-evaluated: there is no contract diagnostic under enforce
// or observe, and the precondition is checked at run time
// (Runnable/init-list-backing-array-contract-run.cpp).  peek_rt is the same
// function without constexpr.  The case is GCC PR125459 comment 6, there
// written with -fimplicit-constexpr and a non-constexpr peek.  The same holds
// for a temporary bound to a reference member of an automatic aggregate, and
// for a widening braced initializer of an automatic variable, which cannot
// narrow.  A conversion that can narrow evaluates its source for the narrowing
// check: braced-init-narrowing-contract.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/init-list-backing-array-contract.C

#include <initializer_list>

struct R {
  int n;
  constexpr int peek(int o) const pre(o < n) { return o; }
  int peek_rt(int o) const pre(o < n) { return o; }
};

unsigned g(const R &r) {
  std::initializer_list<int> l{r.peek(0)};
  return l.size();
}

unsigned h(const R &r) {
  std::initializer_list<int> l{r.peek_rt(0)};
  return l.size();
}

// The object is a local, non-constexpr variable, and the list has more than one
// element.
unsigned k(int n) {
  R r{n};
  std::initializer_list<int> l{r.peek(0), r.peek(1)};
  return l.size();
}

// A temporary bound to a reference member of an automatic aggregate.
struct S {
  const int &m;
};

int aggregate_ref_member(const R &r) {
  S s{r.peek(0)};
  return s.m;
}

// A widening braced initializer, with no temporary.
long widening(const R &r) {
  long x{r.peek(0)};
  return x;
}
