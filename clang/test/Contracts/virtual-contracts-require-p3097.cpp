// Without -fcontracts-p3097 a contract on a virtual function is rejected, as
// [dcl.contract.func] requires, and a note names the flag that allows it
// (P3097).  The base rule alone is Sema/contract-on-virtual-function.cpp.
// This is a documented divergence from GCC, whose base facility accepts
// contracts on a virtual function's first declaration (and separately forbids
// *adding* them in an override; g++.dg/.../dcl.contract.func.p6.C).
// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s

struct B {
  virtual void f(int x) pre(x > 0); // expected-error {{virtual function 'f' cannot have a function-contract-specifier}} expected-note {{'-fcontracts-p3097' allows contracts on virtual functions}}
};

struct D : B {
  void f(int x) override; // no contract here: fine
};
