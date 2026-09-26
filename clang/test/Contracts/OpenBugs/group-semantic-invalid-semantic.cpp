// RUN: not %clang_cc1 -std=c++26 -fcontracts -fcontract-group-evaluation-semantic=foo:bogus -fsyntax-only %s 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-525 in this fork's open-issues/; GCC is correct): for
// -fcontract-group-evaluation-semantic=foo:bogus the diagnostic says
// 'contract group name "bogus" is an invalid value', but "bogus" is the
// semantic, not the group name: err_drv_contract_group_name_invalid's
// select 5 is worded as a group-name error.  The empty-argument shape is
// group-semantic-empty.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-group-semantic-invalid-semantic.C
// (expected pass).

// CHECK: error: {{.*}}semantic{{.*}}bogus
// CHECK-NOT: group name "bogus"

int f(int x) pre(x > 0) { return x; }
