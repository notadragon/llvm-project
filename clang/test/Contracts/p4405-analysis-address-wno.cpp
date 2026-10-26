// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 -fcontract-analysis-semantic=prove -Wno-contract-unanalyzed %libcxx_flags -fsyntax-only -Xclang -verify %s
// REQUIRES: contracts-libcxx

// D4405: -Wno-contract-unanalyzed silences the warning for taking the
// address of a function whose precondition is analyzed with prove or
// diagnose (p4405-analysis-address-flag.cpp), but not the error for one that
// allows no runtime semantic (p4405-analysis-address.cpp).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-analysis-address-wno.C

#include <contracts>

struct always_prove_t {
  using assertion_control_object = always_prove_t;
  static constexpr std::contracts::evaluation_semantic_set
    allowed_semantics{std::contracts::evaluation_semantic::prove};
};
constexpr always_prove_t always_prove{};

int f(int x) pre(x > 0);
int fp(int x) pre<always_prove>(x > 0); // expected-note {{precondition here}}

int (*p)(int) = f;
int (*q)(int) = fp; // expected-error {{taking the address of 'fp'}}
