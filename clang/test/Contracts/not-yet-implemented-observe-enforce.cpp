// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null -verify=reject %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null -verify=reject %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null -verify=reject %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=ignore -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null -verify=accept %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=quick_enforce -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null -verify=accept %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify=accept %s

// Code generation for the observe and enforce evaluation semantics is not yet
// implemented: they need the violation object and a call to the contract
// violation handler.  A contract assertion that reaches code generation with
// either -- enforce is the default -- is an error rather than being dropped;
// -fcontract-evaluation-semantic=ignore and =quick_enforce generate code, and
// nothing is diagnosed without code generation.
// accept-no-diagnostics

int f(int x)
  pre(x > 0)      // reject-error {{cannot compile this contract assertion with the observe or enforce evaluation semantic yet}}
  post(r : r > 0) // reject-error {{cannot compile this contract assertion with the observe or enforce evaluation semantic yet}}
{
  contract_assert(x > 0); // reject-error {{cannot compile this contract assertion with the observe or enforce evaluation semantic yet}}
  return x;
}
