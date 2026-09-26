// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-544 in this fork's open-issues/; GCC crashes on the first
// shape instead): a non-first declaration of a function may not add or change
// contracts ([dcl.contract.func]), but an out-of-line destructor definition
// that does so is accepted -- defaulted or not.  The constructor forms are
// diagnosed (../default-outofline-contract.cpp).
//
// Mirrors: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-dtor-redecl-contracts-not-compared.C
// (expected pass) and default-outofline-adds-contract.C (the defaulted forms)

struct A { ~A(); };
A::~A() pre(true) = default; // expected-error {{differs in contract specifier sequence}}

struct B { ~B(); };
B::~B() pre(true) {} // expected-error {{differs in contract specifier sequence}}

struct C { ~C() pre(true); };
C::~C() pre(false) {} // expected-error {{differs in contract specifier sequence}}

// Notes are not pinned: their wording is the constructor path's today.
// expected-note-re@* 0+ {{{{.*}}}}
