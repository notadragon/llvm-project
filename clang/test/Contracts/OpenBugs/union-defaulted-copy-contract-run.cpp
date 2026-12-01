// RUN: %clangxx -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe %s %libcxx_flags -o %t && %t
// REQUIRES: contracts-libcxx, native
// XFAIL: *

// WATCH (CLANG-930 in this fork's open-issues/).  At run time, the defaulted
// copy constructor and copy assignment operator of a union, defaulted on a
// later declaration, copy the object representation (memcpy) without
// evaluating their contract assertions; union-defaulted-assign-contract-
// constexpr.cpp shows the same in constant evaluation.  The same class as a
// struct is checked.  When the four assertions are evaluated, this XFAIL
// becomes an XPASS, the signal to close the bug.

int checks = 0;
bool check() { ++checks; return true; }

union U {
  int i;
  U() {}
  U(const U &) pre(check()) post(check());
  U &operator=(const U &) pre(check()) post(check());
};
U::U(const U &) = default;
U &U::operator=(const U &) = default;

int main() {
  U a;
  a.i = 1;
  U b(a);
  U c;
  c = a;
  return checks == 4 ? 0 : 1;
}
