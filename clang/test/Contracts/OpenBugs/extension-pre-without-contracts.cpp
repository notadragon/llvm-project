// RUN: %clang_cc1 -std=c++17 -fsyntax-only -verify -verify-ignore-unexpected %s
// RUN: %clang_cc1 -std=c++26 -fno-contracts -fsyntax-only -verify -verify-ignore-unexpected %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-504 in this fork's open-issues/): with contracts off,
// Parser::getContractKeyword still accepts the extension spelling `__pre',
// the contract is built, and the never-initialized contract configuration
// fails an assertion in ContractOptions::initConfig.  Whether the fix
// diagnoses the spelling (as GCC does) or supports it, it must not crash;
// this test ignores the diagnostics and checks only that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-extension-spelling-without-contracts.C,
// an expected pass.

void f(int x) __pre(x > 0) {}
void h(int x) __post(x > 0) {}
