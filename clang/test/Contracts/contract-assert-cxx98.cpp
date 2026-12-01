// RUN: %clang_cc1 -std=c++98 -fcontracts -fsyntax-only -verify %s

// Before C++11, with -fcontracts, contract_assert is a keyword
// (notadragon_wg21 DECISIONS.md E227.8) and introduces an assertion
// statement, as in later modes; before C++26 that is an extension.

void f(int x) { contract_assert(x > 0); } // expected-warning {{assertion statements are a C++2c extension}}
