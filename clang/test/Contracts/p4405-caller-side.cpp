// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -fcontract-configuration-file=%S/p4405-caller-side.json -triple x86_64-unknown-linux-gnu -emit-llvm-only -verify %s

// P4405: a caller-side evaluation with prove or diagnose is diagnosed at the
// call, once per call, with a note at the predicate; the callee-side ones
// here are ignore, so the definitions are not diagnosed.  A call in an
// unevaluated operand evaluates nothing and is not diagnosed.  Caller-side
// checking is otherwise not implemented in Clang, but these two need no
// check, so the configuration draws no warning that it is ignored.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-caller-side.C (the
// constructor and the member function are Clang's own)

int f(int x)
  pre(x > 0)            // expected-note 2 {{the predicate of the contract assertion}}
  post(r: r > 0);       // expected-note 2 {{the predicate of the contract assertion}}

int g(int x) {
  return f(x);          // expected-error {{contract assertion cannot be proven}} \
                        // expected-warning {{contract assertion cannot be proven}}
}

decltype(f(1)) h();

int k(int x) {
  return f(x + 1);      // expected-error {{contract assertion cannot be proven}} \
                        // expected-warning {{contract assertion cannot be proven}}
}

struct S {
  S(int x) pre(x > 0);  // expected-note {{the predicate of the contract assertion}}
  void m(int x) pre(x > 0); // expected-note {{the predicate of the contract assertion}}
};

void use() {
  S s(1);               // expected-error {{contract assertion cannot be proven}}
  s.m(2);               // expected-error {{contract assertion cannot be proven}}
}
