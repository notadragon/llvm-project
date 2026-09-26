// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -x c++-header %s -emit-pch -o %t.pch
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -x c++ -include-pch %t.pch -DUSE_PCH -emit-llvm -o - %s | FileCheck %s

// Expected pass, mirroring GCC's open bug (GCC-546 in that fork's
// open-issues/): precompiling a header that defines a function with a
// checked contract.  GCC crashes while writing the PCH.  Clang writes it,
// and a use through the PCH still calls the checked function.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-pch-checked-contract.C

#ifndef USE_PCH
inline int nf(int x) pre(x > 0) { return x; }
#else
int use() { return nf(1); }
#endif

// CHECK: define {{.*}} @_Z2nfi(
// CHECK: contract.violation
