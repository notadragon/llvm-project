// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-568 in this fork's open-issues/; GCC is correct):
// _Pre / _Post / _ContractAssert are the C (D4299) spellings and must be
// keywords only with -fcontracts-p4299, in either language (ruled in
// DECISIONS.md I3).  Clang enables them for every C++ compile with contracts
// on (KEYCONTRACTS), so declaring them as variables fails.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-underscore-keywords-without-p4299.C
// (expected pass).

int _Pre = 1, _Post = 2, _ContractAssert = 3;
int g() { return _Pre + _Post + _ContractAssert; }
