// RUN: %clangxx -std=c++26 -fcontracts %s %libcxx_flags -o %t && %t
// RUN: %clangxx -std=c++26 -fcontracts -O2 %s %libcxx_flags -o %t.O2 && %t.O2
// REQUIRES: contracts-libcxx, native
// XFAIL: *

// WATCH (CLANG-925 in this fork's open-issues/).  A destructor's
// postconditions are evaluated on normal exit from the destructor
// ([expr.call]), after every subobject has been destroyed.  For a class
// with a virtual base, the complete-object destructor runs them before the
// virtual base is destroyed (member, base, postcondition, virtual base), in
// every semantic and at -O2.  When the postcondition sees the virtual base
// destroyed, this XFAIL becomes an XPASS, the signal to close the bug.

bool vbase_gone = false;
struct V {
  ~V() { vbase_gone = true; }
};
struct S : virtual V {
  ~S() post(vbase_gone) {}
};

int main() {
  { S s; }
  return vbase_gone ? 0 : 1;
}
