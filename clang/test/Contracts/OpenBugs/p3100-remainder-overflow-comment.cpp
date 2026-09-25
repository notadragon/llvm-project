// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontract-configuration-file=%S/p3100-remainder-overflow-comment.json %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-43 in this fork's open-issues/): the P3100 checks on `%'
// describe it inconsistently.  Remainder by zero reports "integer remainder by
// zero", but INT_MIN % -1 reports "signed division overflow".  This test asks
// only that the two remainder checks name the operation the same way.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-p3100-remainder-overflow-comment.C,
// which passes -- GCC calls both "division".

#include <contracts>
#include <cstring>

static const char *last = "";
void handle_contract_violation(const std::contracts::contract_violation &v) {
  last = v.comment();
}

[[gnu::noinline]] int remi(int a, int b) { return a % b; }

int main() {
  volatile int zero = 0;
  remi(1, zero);
  bool zero_says_rem = std::strstr(last, "remainder") != nullptr;
  last = "";
  remi(-__INT_MAX__ - 1, -1);
  bool ovf_says_rem = std::strstr(last, "remainder") != nullptr;
  if (*last == '\0' || zero_says_rem != ovf_says_rem)
    __builtin_abort();
}
