// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -std=c++26 -fcontracts \
// RUN:   -fcontracts-p3100 -emit-llvm -o - %s \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.access:quick_enforce \
// RUN:   | FileCheck %s --check-prefixes=CHECK,ACCESS
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -std=c++26 -fcontracts \
// RUN:   -fcontracts-p3100 -emit-llvm -o - %s \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.indirection:quick_enforce \
// RUN:   | FileCheck %s --check-prefixes=CHECK,INDIR
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -std=c++26 -fcontracts \
// RUN:   -fcontracts-p3100 -emit-llvm -o - %s \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:quick_enforce \
// RUN:   | FileCheck %s --check-prefixes=CHECK,PARENT

// P3100: the null-dereference check reports the .access leaf of
// ub:expr.unary.dereference.nullptr where the indirection is followed by a
// load or store (*p, p->m read or written, p->arr[i] read, p->*pm read), and
// the .indirection leaf where it is not (a reference bound to *p, a member
// call p->f(), the address of a member &p->n or &p->arr[i]).  Configuring one
// leaf guards only its shapes; the parent group still selects both.
// (GCC mirrors: g++.dg/contracts/cpp26/p3100-null-split-access.C,
// p3100-null-split-indirection.C and p3100-null-split-member-access.C,
// -indirection.C and -parent.C; GCC makes the p->*pm read .indirection, a
// defect, gnu_gcc GCC-788, watch tests open-bug-p3100-null-mptr-access.C and
// -indirection.C.  Runnable/p3100-null-split-mptr-offset.cpp pins the .access
// check on a null p with a member at a nonzero offset.)

struct S { int m; int n; int arr[4]; void f(); };

// CHECK-LABEL: define{{.*}} @_Z10shape_loadPi(
// ACCESS: call void @llvm.trap()
// INDIR-NOT: call void @llvm.trap()
// PARENT: call void @llvm.trap()
int shape_load(int *p) { return *p; }

// CHECK-LABEL: define{{.*}} @_Z9shape_refPi(
// ACCESS-NOT: call void @llvm.trap()
// INDIR: call void @llvm.trap()
// PARENT: call void @llvm.trap()
int &shape_ref(int *p) { int &r = *p; return r; }

// CHECK-LABEL: define{{.*}} @_Z10shape_callP1S(
// ACCESS-NOT: call void @llvm.trap()
// INDIR: call void @llvm.trap()
// PARENT: call void @llvm.trap()
void shape_call(S *p) { p->f(); }

// CHECK-LABEL: define{{.*}} @_Z9shape_memP1S(
// ACCESS: call void @llvm.trap()
// INDIR-NOT: call void @llvm.trap()
// PARENT: call void @llvm.trap()
int shape_mem(S *p) { return p->m; }

// CHECK-LABEL: define{{.*}} @_Z10shape_addrP1S(
// ACCESS-NOT: call void @llvm.trap()
// INDIR: call void @llvm.trap()
// PARENT: call void @llvm.trap()
int *shape_addr(S *p) { return &p->n; }

// CHECK-LABEL: define{{.*}} @_Z11shape_storeP1S(
// ACCESS: call void @llvm.trap()
// INDIR-NOT: call void @llvm.trap()
// PARENT: call void @llvm.trap()
void shape_store(S *p) { p->n = 1; }

// CHECK-LABEL: define{{.*}} @_Z16shape_arr_accessP1Si(
// ACCESS: call void @llvm.trap()
// INDIR-NOT: call void @llvm.trap()
// PARENT: call void @llvm.trap()
int shape_arr_access(S *p, int i) { return p->arr[i]; }

// CHECK-LABEL: define{{.*}} @_Z14shape_arr_addrP1Si(
// ACCESS-NOT: call void @llvm.trap()
// INDIR: call void @llvm.trap()
// PARENT: call void @llvm.trap()
int *shape_arr_addr(S *p, int i) { return &p->arr[i]; }

// CHECK-LABEL: define{{.*}} @_Z10shape_mptrP1SMS_i(
// ACCESS: call void @llvm.trap()
// INDIR-NOT: call void @llvm.trap()
// PARENT: call void @llvm.trap()
int shape_mptr(S *p, int S::*pm) { return p->*pm; }

// CHECK-LABEL: define{{.*}} @_Z11shape_chainP1T(
// ACCESS: call void @llvm.trap()
// INDIR-NOT: call void @llvm.trap()
// PARENT: call void @llvm.trap()
struct T { S s; };
int shape_chain(T *p) { return p->s.m; }

// CHECK-LABEL: define{{.*}} @_Z16shape_chain_addrP1T(
// ACCESS-NOT: call void @llvm.trap()
// INDIR: call void @llvm.trap()
// PARENT: call void @llvm.trap()
int *shape_chain_addr(T *p) { return &p->s.m; }
