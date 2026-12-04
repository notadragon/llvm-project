// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify=syntax %s

// Contracts are parsed and their predicates checked, but nothing is built
// from them yet, so a translation unit that has any is rejected when code is
// generated, at its first contract assertion, rather than compiled without
// them.  Nothing is diagnosed without code generation.
// syntax-no-diagnostics

int f(int x)
  pre(x > 0) // expected-error {{cannot compile this contract assertion yet}}
  post(r : r > 0)
{
  contract_assert(x > 0);
  return x;
}
