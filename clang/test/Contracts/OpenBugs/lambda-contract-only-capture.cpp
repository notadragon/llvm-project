// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s

// Expected pass, mirroring GCC's open bug (GCC-503 in that fork's
// bug-reports/): a local entity implicitly captured by a lambda only because
// it is named in contract assertions makes the program ill-formed
// ([expr.prim.lambda.capture]).  GCC misses `this' and a capture made on
// behalf of a lambda inside the predicate (the standard's example f7), and
// crashes after the error for a generic lambda.  Clang diagnoses every shape;
// for the generic lambda it uses the generic "reference to local variable"
// wording rather than the contract-capture one, which this accepts.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-lambda-contract-only-capture.C
// and open-bug-lambda-contract-only-capture-generic.C.

struct S {
  int m;
  void g() {
    auto s1 = [&] pre(m > 0) {};               // expected-error {{'this' is used only in contract assertions}}
    auto s2 = [&] { contract_assert(m > 0); }; // expected-error {{'this' is used only in contract assertions}}
  }
};

void h() {
  bool y = true;
  auto n1 = [=] pre([=] { return y; }()) {};   // expected-error {{local entity 'y' is used only in contract assertions}}
}

void k(int x) {
  auto c = [=] pre(x > 0) {};                  // expected-error {{local entity 'x' is used only in contract assertions}}
}

void gen(int t) {
  auto t1 = [=](auto u) pre(u > t) {};         // expected-error-re {{{{used only in contract assertions|reference to local variable 't'}}}}
  t1(1);
}
