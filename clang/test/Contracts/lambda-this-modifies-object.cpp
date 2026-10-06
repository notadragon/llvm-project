// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -fsyntax-only -verify %s

// Within a contract predicate `this` is a pointer to const
// ([expr.prim.this]), including where a lambda in the predicate captures it,
// so the lambda cannot modify the object through it; it can read it.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-lambda-this-modifies-object.C,
// which GCC fails (GCC-641: it accepts the modifications; stock GCC too).

struct S {
  int m;
  void f() pre([this] { return ++m > 0; }()); // expected-error {{cannot assign to non-static data member because it is considered 'const' inside of a contract}}
  void g() {
    contract_assert([this] { return ++m > 0; }()); // expected-error {{cannot assign to non-static data member because it is considered 'const' inside of a contract}}
    contract_assert([&] { return ++m > 0; }()); // expected-error {{cannot assign to non-static data member because it is considered 'const' inside of a contract}}
    contract_assert([this] { return m > 0; }()); // ok, a read
  }
  void h() pre([=, this] { return ++m > 0; }()); // expected-error {{cannot assign to non-static data member because it is considered 'const' inside of a contract}}
};
