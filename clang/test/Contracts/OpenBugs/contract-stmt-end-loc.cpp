// RUN: %clang_cc1 -std=c++26 -fcontracts -ast-dump %s | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-51 in this fork's open-issues/): ContractStmt::getEndLoc
// returns the end of the last sub-statement rather than the closing paren, so
// the source range of `pre(x > 0   )' and `contract_assert(x > 0   );' stops
// at the `0'.  Every consumer of the range -- diagnostics, fix-its, tooling --
// sees it truncated.
//
// No GCC mirror: Clang AST source ranges have no GCC counterpart.

void f(int x) pre(x > 0   ) {
  contract_assert(x > 0   );
}

// CHECK: ContractStmt {{.*}} <col:15, col:27> pre
// CHECK: ContractStmt {{.*}} <line:13:3, col:27> contract_assert
