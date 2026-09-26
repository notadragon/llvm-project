// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3290 -fcontracts-p4298 %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-527 in this fork's open-issues/): under -fcontracts-p4298,
// std::contracts::handle_enforced_contract_violation(std::nothrow, ...)
// reports noexcept_enforce, and libc++ aborts after a returning handler only
// for enforce.  The [[noreturn]] function returns (segfault at -O0).  A
// SIGABRT handler turns the correct abort into success.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-p4298-nothrow-enforce-returns.C
// (expected pass: libstdc++ aborts).

#include <contracts>
#include <csignal>
#include <cstdlib>
#include <new>

void handle_contract_violation(const std::contracts::contract_violation &) {}

extern "C" void on_abort(int) { std::_Exit(0); }

__attribute__((noinline)) void g() {
  std::contracts::handle_enforced_contract_violation(std::nothrow, "manual");
}

int main() {
  std::signal(SIGABRT, on_abort);
  g();
  return 1; // a [[noreturn]] function returned
}
