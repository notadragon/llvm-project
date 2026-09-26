// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-506 in this fork's open-issues/): a result binding is a
// local entity ([basic.pre]), so it can be named in a lambda's capture list;
// the standard's [expr.prim.id.unqual] example copies it with
// `[=] mutable { ++r; ... }'.  Clang's lambda introducer rejects anything that
// is not a VarDecl ("'r' in capture list does not name a variable").  The
// closure member of a by-copy capture is not const, so ++r in the mutable
// lambda is fine.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-result-binding-lambda-ref-constify.C,
// an expected pass for b0 (GCC also rejects b1, not covered there).

int b0() post(r: [r] { return r; }() > 0) { return 1; }
int b1() post(r: [r]() mutable { return ++r; }() > 0) { return 1; }
