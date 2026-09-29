// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-608 in this fork's open-issues/): a generic lambda's
// by-reference capture in a free function's contract names the captured
// entity, which is const there ([expr.prim.id.unqual]), but modifying it is
// accepted.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-generic-lambda-modifies-param.C

void f(int i) pre([&](auto k) { return ++i > k; }(0)) {} // expected-error {{const}}
void use() { f(1); }
int g() post(r: [&](auto k) { return ++r > k; }(0)) { return 1; } // expected-error {{const}}
