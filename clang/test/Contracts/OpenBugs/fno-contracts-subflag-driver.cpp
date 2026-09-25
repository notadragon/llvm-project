// RUN: %clang -### --target=x86_64-unknown-linux-gnu -std=c++23 -fcontracts-p3400 -fno-contracts-p3400 %s 2>&1 | FileCheck %s
// RUN: %clang --target=x86_64-unknown-linux-gnu -std=c++23 -fcontracts-p3400 -fno-contracts-p3400 -fsyntax-only -Xclang -verify %s
// XFAIL: *

// OPEN BUG (CLANG-54 in this fork's open-issues/; the C shape is
// fno-contracts-p4299-driver.c): tools::wantsCxxContracts asks hasArg for each
// per-paper sub-flag, so a sub-flag that a later -fno-contracts-pNNNN cancels
// still counts.  The driver forwards -fcontracts to cc1 and links
// -lcontracts, and a contract compiles below C++26 although every contracts
// flag on the command line was turned off.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-fno-contracts-subflag.C
// (expected pass: GCC's front end leaves contracts off).

// CHECK-NOT: "-fcontracts"
// CHECK-NOT: "-lcontracts"

int f(int x) pre(x > 0) { return x; } // expected-error {{expected function body after function declarator}}
