// RUN: %clangxx -std=c++23 -fno-contracts -### %s 2>&1 | FileCheck %s
// RUN: %clangxx -std=c++23 -fcontracts -fno-contracts -### %s 2>&1 | FileCheck %s

// Mirror of an open GCC bug (GCC-494 in that fork): the g++ driver links the
// contracts runtime for -fno-contracts.  Clang's driver does not, and this
// pins that.  (Clang's own sub-flag negation, -fno-contracts-pNNNN, is
// CLANG-54 in this fork's open-issues/.)

// CHECK-NOT: "-fcontracts"
// CHECK-NOT: -lcontracts
