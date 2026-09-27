// RUN: %clang_cc1 -std=c++17 -fsyntax-only -verify -verify-ignore-unexpected %s
// RUN: %clang_cc1 -std=c++26 -fno-contracts -fsyntax-only -verify -verify-ignore-unexpected %s
// expected-no-diagnostics

// With contracts off, the extension spelling __contract_assert is diagnosed
// ("requires '-fcontracts'"), not built into a contract; this test ignores
// the diagnostics and checks only that the compiler does not crash.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/extension-spelling-without-contracts.C

void g(int x) { __contract_assert(x > 0); }
