// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3097 -fcontracts-p3098 \
// RUN:   -fsyntax-only -verify %s
// expected-no-diagnostics

// A template's contracts are substituted when it is odr-used, not only when
// its definition is instantiated (p3097-contract-instantiate-on-use.cpp): for
// a postcondition that captures (P3098), the capture list has to substitute
// too, not just the predicate.
//
// GCC mirror: g++.dg/contracts/cpp26/contract-instantiate-on-use.C.

int f();

//===----------------------------------------------------------------------===//
// A pure virtual whose postcondition captures (P3098): the capture list has to
// substitute too, not just the predicate.
//===----------------------------------------------------------------------===//

template <class T> struct PureCapturing {
  virtual int get() const post [old = f()] (old == f()) = 0;
};

struct ConcreteCapturing : PureCapturing<int> {
  int get() const override post [old = f()] (old == f()) { return 0; }
};

void use_pure_capturing(PureCapturing<int> &a) { a.get(); }
