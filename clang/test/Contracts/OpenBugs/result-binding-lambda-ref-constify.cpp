// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-506 in this fork's open-issues/): the result binding is
// const in a postcondition's predicate, including through a by-reference
// capture of a lambda there ([expr.prim.id.unqual]).  Clang builds no capture
// for it and does not constify the reference, so ++r is accepted.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-result-binding-lambda-ref-constify.C,
// an expected pass.

int b2() post(r: [&] { return ++r; }() > 0) { return 1; } // expected-error {{cannot assign to}}
