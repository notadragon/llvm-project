// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=enforce -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-643 in this fork's open-issues/).
//
// A postcondition capture (P3098) is declared inside the contract assertion
// and is not const-ified, so a mutable lambda in the predicate that captures
// it by copy has a member of its type (int) and may modify that copy.  Clang
// makes the copy const ("cannot assign to variable 'old' with
// const-qualified type 'const int'").  When it is accepted, the XFAIL
// becomes an XPASS.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p3098-lambda-copies-capture.C
// in the gnu_gcc fork (its `k' and `k2'), which passes.

int k(int y) post [old = y] ([=]() mutable { return ++old > 1; }()) { return y; }
int k2(const int y) post [old = y] ([=]() mutable { return ++old > 1; }() && old == y) {
  return y;
}
