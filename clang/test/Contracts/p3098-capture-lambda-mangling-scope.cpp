// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=quick_enforce -triple x86_64-linux-gnu -emit-llvm -o - %s | FileCheck %s

// P3098: a lambda-expression in the initializer of a postcondition's capture
// is part of the postcondition specifier, and its closure type is numbered
// within that specifier with the predicate's (Ec [<specifier number>] _),
// apart from the body's.

// CHECK-DAG: define linkonce_odr {{.*}} @_ZZ2pciEc0_NKUliE_clEi(
// CHECK-DAG: define linkonce_odr {{.*}} @_ZZ2pciEc0_NKUliE0_clEi(
// CHECK-DAG: define linkonce_odr {{.*}} @_ZZ2pciENKUliE_clEi(
inline int pc(const int x)
  pre(x > 0)
  post [g = [](int q) { return q; }] (r: g(r) > 0 && [](int q) { return q > 0; }(r))
{ return [](int q) { return q; }(x); }

int use(int a) { return pc(a); }
