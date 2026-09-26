// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-541 in this fork's open-issues/; GCC has it too): a
// postcondition result name that conflicts with a declaration in the nearest
// enclosing lambda scope -- here an init-capture -- makes the program
// ill-formed ([basic.scope.scope]), but it is accepted.  The parameter case
// is diagnosed (result-name-shadows-parameter.cpp).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-result-name-shadows-parameter.C

auto l = [x = 1](int y) post(x : x > 0) { return y; }; // expected-error {{result name}}
