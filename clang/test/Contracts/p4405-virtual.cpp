// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3097 -fcontracts-p4405 -fcontract-evaluation-semantic=diagnose -triple x86_64-unknown-linux-gnu -emit-llvm -o - -verify %s | FileCheck %s

// P4405: the contracts of a virtual function (P3097) under diagnose (as
// under prove) are diagnosed in the function's own body.  A virtual call
// builds no contract wrapper for them -- they have no run-time effect -- so
// they are diagnosed once.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-virtual.C (with prove;
// GCC builds the wrapper and diagnoses the contracts there again, at the
// same place; B::h is defined out of line here so that its body is emitted)

struct B {
  virtual int h(int x)
    pre(x > 0); // expected-warning {{contract assertion cannot be proven}}
};

int B::h(int x) { return x; }

int call(B &b) { return b.h(1); }

// CHECK: define{{.*}} @_Z4callR1B(
// CHECK-NOT: __contract_wrapper
