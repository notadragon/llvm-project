// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=ignore -fsyntax-only -verify %s

// Mirror of an open GCC bug (GCC-517 in that fork, reproduces on stock GCC):
// a postcondition result name that conflicts with a parameter is ill-formed
// ([basic.scope.scope]) whatever the evaluation semantic and whether or not
// the declaration is a definition.  GCC diagnoses it only in a definition
// whose contracts are checked; Clang diagnoses both of these under ignore,
// and this pins that.  The lambda-capture case, which Clang misses, is in
// result-name-shadows-lambda-capture.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-result-name-shadows-parameter.C

int f(int r) post(r : r > 0) { return r; } // expected-error {{declaration of result name 'r' shadows parameter}} expected-note {{previous declaration is here}}
int g(int r) post(r : r > 0);              // expected-error {{declaration of result name 'r' shadows parameter}} expected-note {{previous declaration is here}}
