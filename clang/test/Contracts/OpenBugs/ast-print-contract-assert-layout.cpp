// RUN: %clang_cc1 -std=c++26 -fcontracts -ast-print %s | FileCheck %s --strict-whitespace
// XFAIL: *

// OPEN BUG (CLANG-526 in this fork's open-issues/): StmtPrinter::VisitContractStmt
// prints a contract_assert with no Indent() and no trailing newline, so it
// lands at column 0 with the next statement on the same line:
// `contract_assert(x != 0);    return x;'.  The virt-specifier order shape
// is ast-print-contract-after-virt-specifier.cpp.
//
// No GCC mirror: -ast-print has no GCC counterpart.

int h(int x) { contract_assert(x != 0); return x; }

// CHECK:      {{^}}int h(int x) {{[{]}}
// CHECK-NEXT: {{^}}    contract_assert(x != 0);{{$}}
// CHECK-NEXT: {{^}}    return x;{{$}}
