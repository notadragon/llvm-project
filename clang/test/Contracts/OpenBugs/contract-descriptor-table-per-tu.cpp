// RUN: %clang_cc1 -std=c++26 -fcontracts -emit-llvm -o - %s | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-659 in this fork's open-issues/): each contract check
// emits its own copy of the descriptor table, where one per translation unit
// is meant to serve them all; the lookup that should find the first copy
// skips internal globals.

void f(int x) pre(x > 0) {}
void g(int x) pre(x > 1) {}

// CHECK: @__clang_contract_desc_basic = internal
// CHECK-NOT: @__clang_contract_desc_basic.
