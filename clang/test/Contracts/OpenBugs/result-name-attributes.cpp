// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-37 in this fork's open-issues/): a result-name-introducer
// is an attributed-identifier followed by `:', so the result name may carry
// an attribute-specifier-seq.  `post (r [[maybe_unused]] : r > 0)' is
// rejected with "an attribute list cannot appear here".
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-result-name-attributes.C,
// which passes -- GCC accepts it.

int f(int x) post(r [[maybe_unused]] : r > 0) { return x; }
