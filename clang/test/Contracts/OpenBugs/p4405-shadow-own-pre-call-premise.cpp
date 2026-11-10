// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 %libcxx_flags -O2 -S -emit-llvm -o %t.ll -Xclang -verify %s
// REQUIRES: contracts-libcxx
// XFAIL: *

// WATCH (CLANG-918 in this fork's open-issues/).  P4405 proof shadow: a
// function's own precondition evaluated with a semantic that does not
// evaluate it (prove's runtime ignore, ignore) is no premise in its body
// when its predicate calls a function, even an inline accessor free of side
// effects, so the body's call c.get() is not proven.  The same precondition
// written c.p != nullptr is a premise.  When use1 and use2 are proven, this
// XFAIL becomes an XPASS.

#include <contracts>
using namespace std::contracts::labels;

struct C {
  int *p;
  int *get() const pre<always_prove>(p) { return p; }
  int *raw() const { return p; }
};

void use1(C &c) pre<always_prove>(c.raw() != nullptr) { c.get(); } // OK
void use2(C &c) pre<always_ignore>(c.raw() != nullptr) { c.get(); } // OK

// expected-no-diagnostics
