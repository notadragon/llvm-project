// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=quick_enforce -triple x86_64-linux-gnu \
// RUN:   -Wno-TU-local-entity-exposure %t/m.cppm -emit-module-interface -o %t/m.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=quick_enforce -triple x86_64-linux-gnu \
// RUN:   -fmodule-file=m=%t/m.pcm %t/use-m.cpp -emit-llvm -o - | FileCheck %t/use-m.cpp
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=quick_enforce -triple x86_64-linux-gnu -I%t \
// RUN:   %t/a.cppm -emit-module-interface -o %t/a.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=quick_enforce -triple x86_64-linux-gnu -I%t \
// RUN:   %t/b.cppm -emit-module-interface -o %t/b.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=quick_enforce -triple x86_64-linux-gnu -I%t \
// RUN:   -fmodule-file=a=%t/a.pcm -fmodule-file=b=%t/b.pcm %t/use-ab.cpp -emit-llvm -o - | FileCheck %t/use-ab.cpp

// The closure types in the function contract specifiers of a function
// attached to a named module are numbered within their specifiers too, and
// an importer emits them under those names.  A header included in the global
// module fragments of two modules gives the same closure types, which an
// importer of both merges, apart from the body's.

//--- m.cppm
export module m;
export inline int f(int x) pre([](int q) { return q > 0; }(x)) {
  return [](int q) { return q; }(x);
}

//--- use-m.cpp
import m;
int use(int a) { return f(a); }

// CHECK-LABEL: define linkonce_odr {{.*}} i32 @_ZW1m1fi(
// CHECK: call {{.*}} i1 @_ZZW1m1fiEc_NKUliE_clEi(
// CHECK: call {{.*}} i32 @_ZZW1m1fiENKUliE_clEi(
// CHECK-DAG: define linkonce_odr {{.*}} i1 @_ZZW1m1fiEc_NKUliE_clEi(
// CHECK-DAG: define linkonce_odr {{.*}} i32 @_ZZW1m1fiENKUliE_clEi(

//--- hdr.h
#ifndef HDR_H
#define HDR_H
inline int hf(int x) pre([](int q) { return q > 0; }(x)) post(r: [](int q) { return q > 0; }(r)) {
  return [](int q) { return q; }(x);
}
#endif

//--- a.cppm
module;
#include "hdr.h"
export module a;
export int fa(int x) { return hf(x); }

//--- b.cppm
module;
#include "hdr.h"
export module b;
export int fb(int x) { return hf(x); }

//--- use-ab.cpp
#include "hdr.h"
import a;
import b;
int use(int x) { return fa(x) + fb(x) + hf(x); }

// CHECK-LABEL: define linkonce_odr {{.*}} i32 @_Z2hfi(
// CHECK: call {{.*}} i1 @_ZZ2hfiEc_NKUliE_clEi(
// CHECK: call {{.*}} i32 @_ZZ2hfiENKUliE_clEi(
// CHECK: call {{.*}} i1 @_ZZ2hfiEc0_NKUliE_clEi(
// CHECK-DAG: define linkonce_odr {{.*}} i1 @_ZZ2hfiEc_NKUliE_clEi(
// CHECK-DAG: define linkonce_odr {{.*}} i1 @_ZZ2hfiEc0_NKUliE_clEi(
// CHECK-DAG: define linkonce_odr {{.*}} i32 @_ZZ2hfiENKUliE_clEi(
