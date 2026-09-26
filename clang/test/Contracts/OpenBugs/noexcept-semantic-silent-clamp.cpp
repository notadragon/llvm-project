// RUN: %clangxx -std=c++26 -fcontracts -fcontract-evaluation-semantic=noexcept_enforce -fsyntax-only %s > %t.out 2>&1 || true
// RUN: FileCheck %s < %t.out
// XFAIL: *

// OPEN BUG (CLANG-560 in this fork's open-issues/; GCC has it too):
// -fcontract-evaluation-semantic=noexcept_enforce without -fcontracts-p4298 is
// accepted and silently becomes enforce, although -fcontracts-p4298 is what
// enables the noexcept semantics.  A warning or an error naming
// -fcontracts-p4298 both satisfy the test.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-noexcept-semantic-silent-clamp.C,
// where it fails the same way.

// CHECK: {{warning|error}}: {{.*}}-fcontracts-p4298

int f(int x) pre(x > 0) { return x; }
