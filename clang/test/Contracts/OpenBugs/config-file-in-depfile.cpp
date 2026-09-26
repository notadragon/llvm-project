// RUN: %clang -std=c++26 -fcontracts -fcontract-configuration-file=%S/config-file-in-depfile.json -MD -MF %t.d -c %s -o %t.o
// RUN: FileCheck --input-file=%t.d %s
// XFAIL: *

// OPEN BUG (CLANG-522 in this fork's open-issues/; GCC has it too): the
// contract configuration file changes the generated code but is not recorded
// in the -MD dependency file (unlike -fsanitize-ignorelist=), so editing it
// does not trigger a rebuild.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-config-file-in-depfile.C
// (XFAIL there too).

// CHECK: config-file-in-depfile.json

int f(int x) pre(x > 0) { return x; }
