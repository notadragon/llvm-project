// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -std=c++26 -fcontracts \
// RUN:   -fcontracts-p3100 -emit-llvm -o - %s \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.add.out.of.bounds.known:quick_enforce \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.invalid.known:quick_enforce \
// RUN:   | FileCheck %s

// P3100: with the known-bound checks (ub:expr.add.out.of.bounds.known) and
// the past-the-end indirection check (ub:expr.unary.dereference.invalid.known)
// configured, nested arithmetic and an indirection through it at a constant
// position within the array emit no check; the same arithmetic at a run-time
// position does.  A subscript of it at a constant position emits only a
// guard whose condition is the constant false, as a constant subscript of
// the array itself does (`a[2]`, `&a[2]`): never taken, but not folded away
// at -O0, where GCC emits nothing (CLEANUP.md CLANG-739).
// (GCC mirror: g++.dg/contracts/cpp26/p3100-arith-bounds-nested-const.C)

int a[4];

// CHECK-LABEL: define{{.*}} @_Z6nestedv(
// CHECK-NOT: call void @llvm.trap()
// CHECK: ret ptr
int *nested() { return (a + 1) + 3; }

// CHECK-LABEL: define{{.*}} @_Z5derefv(
// CHECK-NOT: call void @llvm.trap()
// CHECK: ret i32
int deref() { return *(a + 1 + 2); }

// CHECK-LABEL: define{{.*}} @_Z6directv(
// CHECK-NOT: call void @llvm.trap()
// CHECK: ret i32
int direct() { return *(a + 3); }

// CHECK-LABEL: define{{.*}} @_Z3subv(
// CHECK-NOT: br i1 {{true|%}}
// CHECK: br i1 false
// CHECK-NOT: br i1 {{true|%}}
// CHECK: ret i32
int sub() { return (a + 1)[2]; }

// CHECK-LABEL: define{{.*}} @_Z7subaddrv(
// CHECK-NOT: br i1 {{true|%}}
// CHECK: br i1 false
// CHECK-NOT: br i1 {{true|%}}
// CHECK: br i1 false
// CHECK-NOT: br i1 {{true|%}}
// CHECK: ret ptr
int *subaddr() { return &(a + 1)[2]; }

// CHECK-LABEL: define{{.*}} @_Z10nested_vari(
// CHECK: call void @llvm.trap()
// CHECK: ret ptr
int *nested_var(int j) { return (a + 1) + j; }
