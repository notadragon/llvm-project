// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-497 in this fork's open-issues/): a replacement
// ::handle_contract_violation defined inside an `extern "C++" { }' block is
// not installed.  CodeGenModule emits the __handle_contract_violation alias
// only when the function's DeclContext is the translation unit, and here it
// is the LinkageSpecDecl, so the default handler runs instead.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-handler-in-linkage-spec.C,
// an expected pass.

#include <contracts>

static int handled = 0;

extern "C++" {
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++handled;
}
}

void f(int x) pre(x > 0) {}

int main() {
  f(-1);
  if (handled != 1)
    __builtin_abort();
}
