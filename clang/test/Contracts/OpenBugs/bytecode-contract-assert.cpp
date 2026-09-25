// RUN: %clang_cc1 -std=c++26 -fcontracts -fexperimental-new-constant-interpreter -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-52 in this fork's open-issues/): the bytecode constant
// interpreter (clang/lib/AST/ByteCode/) has no ContractStmt support.  A
// constexpr function containing a contract_assert that holds cannot be
// evaluated at all, so a valid constant initializer is rejected.  The default
// evaluator accepts it.  The pre/post shape is
// bytecode-pre-post-violation.cpp.
//
// No GCC mirror: GCC has one constant evaluator.

constexpr int f(int x) { contract_assert(x > 1); return x; }
constexpr int c = f(5);
