// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s

// Expected pass, mirroring GCC's open bug (GCC-507 in that fork's
// bug-reports/): the implicit (*this). transformation of a member named
// inside a lambda in a constructor precondition still occurs in the
// predicate ([expr.prim.id.general]), so it is ill-formed.  GCC accepts it;
// Clang diagnoses it, and this pins that.  Clang then adds a cascade ("value
// of type 'void' is not contextually convertible to 'bool'", the lambda's
// return type deduced from the failed return), which is tolerated here.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-ctor-pre-member-in-lambda.C

struct S {
  int m;
  S(unsigned) pre([&] { return m > 0; }()); // expected-error {{cannot access non-static member 'm' in the precondition of a constructor}} \
                                            // expected-error 0-1 {{not contextually convertible to 'bool'}}
  S(long) pre([this] { return this->m > 0; }());
  S(char) pre([] { struct L { int q; int get() { return q; } }; return true; }());
  S(int) pre(m > 0); // expected-error {{cannot access non-static member 'm' in the precondition of a constructor}}
};
