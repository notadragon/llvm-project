// RUN: %clangxx -std=c++26 -fcontracts %s %libcxx_flags -o %t && %t
// RUN: %clangxx -std=c++26 -fcontracts -O2 %s %libcxx_flags -o %t.O2 && %t.O2
// REQUIRES: contracts-libcxx, native
// XFAIL: *

// WATCH (CLANG-931 in this fork's open-issues/).  A virtual call in a
// destructor's precondition must resolve to the destructor's own class's
// final overrider ([class.cdtor]p4): the destructor has begun.  The vptr is
// set to the class's vtable only after the precondition is checked (or the
// store is elided), so the call reaches the more-derived overrider and the
// precondition fails.  When it sees P's overrider, this XFAIL becomes an
// XPASS, the signal to close the bug.

struct P {
  virtual int id() const { return 1; }
  ~P() pre(id() == 1) {}
};
struct D : P {
  int id() const override { return 2; }
};
struct PB {
  virtual int id() const { return 1; }
  ~PB() pre(id() == 1) { asm volatile(""); }
};
struct DB : PB {
  int id() const override { return 2; }
};

int main() {
  { D d; }
  { DB d; }
}
