// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-518 in this fork's open-issues/; GCC is correct): a lambda
// in a postcondition that uses the result name by implicit capture cannot be
// constant-evaluated ("subexpression not valid in a constant expression"):
// VisitResultNameDecl looks for the result slot in Info.CurrentCall, which is
// the lambda's frame, not the frame of the function that owns the result
// name.  At run time it works.  The explicit-capture shape is
// result-name-explicit-capture.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-result-name-in-lambda.C
// (expected pass).

constexpr int fl(const int x) post(r : [&] { return r == x; }()) { return x; }
static_assert(fl(4) == 4);
