// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s

// Expected pass, mirroring GCC's open bug (GCC-552 in that fork's
// bug-reports/): the two declarations of an explicit specialization have
// different preconditions, which is ill-formed.  GCC never compares them.
// Clang diagnoses it.  (The omitted-contract shape is
// explicit-spec-contract-dropped.cpp, CLANG-553, which Clang gets wrong.)
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-explicit-spec-contract-mismatch.C

template <class T> void ft(T x);
template <> void ft<int>(int x) pre(x > 5); // expected-note {{contract previously specified with a non-equivalent condition}}
template <> void ft<int>(int x) pre(x > 6) {} // expected-error {{function redeclaration differs in contract specifier sequence}} \
                                              // expected-note {{in contract specified here}}
