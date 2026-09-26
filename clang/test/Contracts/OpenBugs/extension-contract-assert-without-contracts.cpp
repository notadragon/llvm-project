// RUN: %clang_cc1 -std=c++17 -fsyntax-only -verify -verify-ignore-unexpected %s
// RUN: %clang_cc1 -std=c++26 -fno-contracts -fsyntax-only -verify -verify-ignore-unexpected %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-504 in this fork's open-issues/): with contracts off,
// `__contract_assert' is still a keyword (a KEYCXX11 alias), the statement is
// built, and the never-initialized contract configuration fails an assertion
// in ContractOptions::initConfig.  Whether the fix diagnoses the spelling
// (as GCC does) or supports it, it must not crash; this test ignores the
// diagnostics and checks only that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-extension-spelling-without-contracts.C,
// an expected pass.

void g(int x) { __contract_assert(x > 0); }
