// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s

// Mirror of an open GCC bug (GCC-88 in that fork): without -fcontracts-p3400
// GCC diagnoses an assertion-control label and skips its <...>, but the skip
// stops at a '>' inside parentheses and the remainder produces a cascade of
// parse errors.  Clang reports only the label error, and this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-label-recovery-parens.C

struct L { using assertion_control_object = L; };
constexpr L l{};
constexpr L pick(bool) { return l; }

int f(int x) pre<pick(1 > 0)>(x > 0); // expected-error {{assertion-control labels require '-fcontracts-p3400'}}
int g(int x) pre<l>(x > 0); // expected-error {{assertion-control labels require '-fcontracts-p3400'}}
