// RUN: %clang_cc1 -std=c++17 -fsyntax-only -verify -verify-ignore-unexpected %s
// RUN: %clang_cc1 -std=c++26 -fno-contracts -fsyntax-only -verify -verify-ignore-unexpected %s
// expected-no-diagnostics

// With contracts off, the extension spelling __pre is not a contract
// keyword, so no contract is built; this test ignores the diagnostics and
// checks only that the compiler does not crash.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/extension-spelling-without-contracts.C

void f(int x) __pre(x > 0) {}
void h(int x) __post(x > 0) {}
