// RUN: not %clang_cc1 -std=c++26 -fcontracts -fsyntax-only %s 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-640).  When a redeclaration names no parameter that a
// postcondition on another declaration odr-uses and it is not const, the
// error is right but prints a null name: "parameter (null) referenced in
// contract postcondition must be declared const".  When the diagnostic names
// the parameter some other way (or says it is unnamed), the XFAIL becomes an
// XPASS, the signal to close the bug.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/postcondition-unnamed-param-redecl.C
// in the gnu_gcc fork, which passes.  Found by the EDG fork's
// sema/postcondition_params_redecl test.

void r(const int b) post(b > 0);
void r(int);

// CHECK: :[[@LINE-2]]:{{[0-9]+}}: error:
// CHECK-NOT: (null)
// CHECK-SAME: referenced in contract postcondition must be declared const
