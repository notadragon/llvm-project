// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontract-configuration-file=%S/p3100-enum-from-float.json %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-552 in this fork's open-issues/; GCC has it too, in a
// different form): a static_cast from floating point to an enumeration
// without a fixed underlying type converts to the underlying type and then
// to the enumeration ([expr.static.cast]), so an out-of-range result is
// ub:expr.static.cast.enum.outside.range exactly as for an integer source.
// The P3100 enum-range guard in EmitScalarConversion only fires for an
// integer source, so the float cast is not checked and 7 escapes.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-p3100-enum-from-float.C

#include <contracts>
#include <cstring>

static int reported = 0;
void handle_contract_violation(const std::contracts::contract_violation &v) {
  if (std::strstr(v.comment(), "enumeration"))
    ++reported;
}

enum E { a, b, c }; // range of values 0..3
volatile double d = 7.0;
volatile int i = 7;

int main() {
  E e1 = static_cast<E>(i); // control: reported
  if (reported != 1)
    __builtin_abort();
  E e2 = static_cast<E>(d); // must be reported the same way
  if (reported != 2)
    __builtin_abort();
  (void)e1;
  (void)e2;
}
