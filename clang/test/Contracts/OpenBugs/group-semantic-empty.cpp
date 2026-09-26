// RUN: not %clang -std=c++26 -fcontracts -fcontract-group-evaluation-semantic= -fsyntax-only %s 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-525 in this fork's open-issues/; GCC is correct): an empty
// -fcontract-group-evaluation-semantic= is accepted silently.  The option is
// CommaJoined, so an empty value produces no values and
// ContractGroupDiagnostic::Empty is unreachable from the flag.  The
// invalid-semantic wording shape is group-semantic-invalid-semantic.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-group-semantic-empty.C
// (expected pass).

// CHECK: error: {{.*}}-fcontract-group-evaluation-semantic=

int f(int x) pre(x > 0) { return x; }
