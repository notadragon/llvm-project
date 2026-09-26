// RUN: %clangxx -std=c++26 %s -fcontracts-p3100 -fcontract-group-evaluation-semantic=ub:expr.mul.div.by.zero:observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-555 in this fork's open-issues/; GCC has it too):
// -fcontract-group-evaluation-semantic= splits its argument at the first ':',
// so a P3100 group, whose name always contains ':' ("ub:..."), cannot be
// named: "ub:expr.mul.div.by.zero:observe" is rejected as an invalid group
// name.  Once fixed, the division by zero is observed and the program
// continues.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-group-semantic-colon.C,
// where it fails the same way.

volatile int z = 0;

int main() {
  int l = 10 / z;   // observe (from the group option): continues
  (void)l;
  return 0;
}
