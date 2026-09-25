// RUN: %clang_cc1 -std=c++20 -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-39 in this fork's bug-reports/; stock Clang has it, no
// contracts involved): a requires-clause may only appear on a declarator that
// declares a templated function ([dcl.decl.general]), but
// `typedef int F (int) requires true;' is accepted.  The same clause on a
// variable is diagnosed (the control).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-typedef-requires-clause.C,
// which passes -- GCC diagnoses it.

typedef int F (int) requires true; // expected-error {{requires clause}}

int x requires true;               // expected-error {{trailing requires clause can only be used when declaring a function}}
