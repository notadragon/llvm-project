// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
//
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce \
// RUN:   %t/mod.cppm -emit-module-interface -o %t/mod.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce \
// RUN:   -fprebuilt-module-path=%t %t/use.cpp -emit-llvm -o - | FileCheck %s

// Expected pass, mirroring GCC's open bug (GCC-547 in that fork's
// open-issues/): an exported inline function with a checked contract.  GCC
// crashes while writing the CMI.  Clang writes the module interface, and the
// importer's copy of the function is still checked.
//
// Mirror: gcc/testsuite/g++.dg/modules/open-bug-inline-checked-contract-cmi.C

//--- mod.cppm
export module mod;
export inline int ni(int x) pre(x > 0) { return x; }

//--- use.cpp
import mod;
int use() { return ni(1); }

// CHECK: define {{.*}} @_ZW3mod2nii(
// CHECK: contract.violation
