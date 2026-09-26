// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontract-configuration-file=%S/p3100-oob-incdec.json %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-495 in this fork's open-issues/): under P3100 the array
// bounds check lets an index equal to the bound through for `a[N]++' and
// `++a[N]' (the write lands in the next member), because the increment and
// decrement operators take the operand's lvalue without marking it accessed,
// so the check allows the one-past address.  A plain store is reported.
// (Stock -fsanitize=array-bounds has the same hole.)
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-p3100-oob-incdec.C,
// an expected pass.

#include <contracts>

static int reported = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++reported;
}

struct S { int a[4]; int guard; };

int main(int argc, char **) {
  int i = argc + 3;   // 4 == bound, not a constant
  {
    S s{};
    s.a[i] = 1;       // control
    if (reported != 1 || s.guard != 0)
      __builtin_abort();
  }
  {
    S s{};
    s.a[i]++;
    if (reported != 2 || s.guard != 0)
      __builtin_abort();
  }
  {
    S s{};
    ++s.a[i];
    if (reported != 3 || s.guard != 0)
      __builtin_abort();
  }
  {
    S s{};
    int *p = &s.a[i]; // one-past address: not a violation
    (void)p;
    if (reported != 3)
      __builtin_abort();
  }
}
