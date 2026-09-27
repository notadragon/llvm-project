// RUN: %clangxx -std=c++23 -fno-contracts -### %s 2>&1 | FileCheck %s
// RUN: %clangxx -std=c++23 -fcontracts -fno-contracts -### %s 2>&1 | FileCheck %s

// The driver does not link the contracts runtime for -fno-contracts.
// (Sub-flag negation, -fno-contracts-pNNNN, is CLANG-54 in this fork's
// open-issues/.)

// CHECK-NOT: "-fcontracts"
// CHECK-NOT: -lcontracts
