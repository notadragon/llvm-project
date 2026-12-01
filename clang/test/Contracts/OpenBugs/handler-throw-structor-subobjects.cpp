// RUN: %clangxx -std=c++26 -fcontracts %s %libcxx_flags -o %t && %t
// REQUIRES: contracts-libcxx, native
// XFAIL: *

// WATCH (CLANG-933 in this fork's open-issues/).  When the contract-
// violation handler exits via an exception from a constructor's
// postcondition, the constructed subobjects are destroyed ([except.ctor]);
// so are they when it exits from a destructor's precondition (the
// destructor's subobjects are still destroyed on that exit).  Neither member
// is destroyed today.  When both are, this XFAIL becomes an XPASS, the
// signal to close the bug.

#include <contracts>

void handle_contract_violation(const std::contracts::contract_violation &) {
  throw 42;
}

int live = 0;
struct M {
  M() { ++live; }
  ~M() { --live; }
};
struct C {
  M m;
  C() post(false) {}
};
struct D {
  M m;
  ~D() noexcept(false) pre(false) {}
};

int main() {
  try { C c; } catch (int) {}
  if (live != 0)
    return 1;
  try { D d; } catch (int) {}
  return live == 0 ? 0 : 2;
}
