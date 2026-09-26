// RUN: c-index-test -test-load-source local -std=c++26 -fcontracts %s | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-520 in this fork's open-issues/): libclang (ASTUnit) never
// goes through CompilerInstance::ExecuteAction, the only eager
// ContractOptions::initConfig(&Diags, &VFS) call, so the first
// resolveContractSemantic builds the contract configuration lazily with no
// DiagnosticsEngine and fails the assertion `Diags && "contract configuration
// initialized without a DiagnosticsEngine"' ("libclang: crash detected during
// parsing").  clang-check (tooling, via ExecuteAction) is fine.
//
// No GCC mirror: libclang has no GCC counterpart.

int f(int x) pre(x > 0) { return x; }
int g() { return f(1); }

// CHECK: FunctionDecl=f:[[@LINE-3]]:5 (Definition)
// CHECK: FunctionDecl=g:[[@LINE-3]]:5 (Definition)
