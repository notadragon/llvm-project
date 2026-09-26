// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-518 in this fork's open-issues/; GCC is correct): a result
// binding is a local entity ([basic.pre]) and so can be named in a
// simple-capture, but Clang rejects `[r]' with "'r' in capture list does not
// name a variable": the capture-list lookup accepts only variables.  The
// constant-evaluation shape is constexpr-result-name-in-lambda.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-result-name-in-lambda.C
// (expected pass).

int fc(const int x) post(r : [r] { return r > 0; }()) { return x; }
