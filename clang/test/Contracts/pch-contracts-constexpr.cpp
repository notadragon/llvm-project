// RUN: rm -rf %t
// RUN: split-file %s %t
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -x c++-header -emit-pch -o %t/h.pch %t/h.h
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -include-pch %t/h.pch -fsyntax-only -verify %t/use.cpp

// Contract assertions declared in a precompiled header are checked in
// constant evaluation: a function's, a function template's instantiated only
// after the PCH (precondition and postcondition), a constructor's, a member
// function's precondition and contract_assert, and a lambda's.  A
// redeclaration after the PCH may repeat the contracts, also after a
// redeclaration in the header that omits them, and may not change them.
// (EDG shape: pch/constexpr.)
//
// GCC: gcc/testsuite/g++.dg/pch/contract-constexpr.C, and the GCC watch
// tests for what it gets wrong there (the template, the redeclarations):
// g++.dg/pch/open-bug-contract-template-after-pch.C and
// open-bug-contract-redecl-after-pch.C.

//--- h.h
constexpr int cf(int x) pre(x > 0) { return x; }
template <class T> constexpr T ct(T x) pre(x > 0) post(r: r < 9) { return x; }
struct S {
  constexpr S(int x) pre(x > 0) : v(x) {}
  constexpr int mf(int x) const pre(x < v) { contract_assert(x != 2); return x; }
  int v;
};
constexpr auto lam = [](int x) pre(x > 0) { return x; };
int nf(int x) pre(x > 1);
int nf(int x);
int nf2(int x) pre(x > 1);

//--- use.cpp
// expected-error@h.h:1 {{contract failed during execution of constexpr function}}
// expected-error@h.h:2 2 {{contract failed during execution of constexpr function}}
// expected-error@h.h:4 {{contract failed during execution of constexpr function}}
// expected-error@h.h:5 2 {{contract failed during execution of constexpr function}}
// expected-error@h.h:8 {{contract failed during execution of constexpr function}}
static_assert(cf(1) == 1);
static_assert(cf(0) == 0);      // expected-error {{not an integral constant expression}} expected-note {{in call to}}
static_assert(ct(1) == 1);
static_assert(ct(0) == 0);      // expected-error {{not an integral constant expression}} expected-note {{in call to}}
static_assert(ct(9L) == 9);     // expected-error {{not an integral constant expression}} expected-note {{in call to}}
static_assert(S(5).v == 5);
static_assert(S(0).v == 0);     // expected-error {{not an integral constant expression}} expected-note {{in call to}}
static_assert(S(5).mf(4) == 4);
static_assert(S(5).mf(6) == 6); // expected-error {{not an integral constant expression}} expected-note {{in call to}}
static_assert(S(5).mf(2) == 2); // expected-error {{not an integral constant expression}} expected-note {{in call to}}
static_assert(lam(1) == 1);
static_assert(lam(0) == 0);     // expected-error {{not an integral constant expression}} expected-note {{in call to}}
int nf(int x) pre(x > 1);       // OK, the same contracts
int nf2(int x) pre(x > 2);      // expected-error {{function redeclaration differs in contract specifier sequence}} expected-note {{in contract specified here}}
// expected-note@h.h:11 {{contract previously specified with a non-equivalent condition}}
