// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -Wunused -Wshadow-all -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-955 in this fork's open-issues/).  A result name the
// predicate never uses draws -Wunused, and a result name that hides an
// outer declaration draws -Wshadow, as a structured binding does
// (notadragon_wg21 DECISIONS.md E229).  Neither warns.  When both do, this
// XFAIL becomes an XPASS, the signal to close the task.

int f() post(r : true); // expected-warning {{unused}}

int g;
int h() post(g : g > 0); // expected-warning {{shadows}}
