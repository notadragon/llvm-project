// RUN: %clangxx -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe %s %libcxx_flags -o %t && %t
// REQUIRES: contracts-libcxx, native

// At run time, the contract assertions of a union's copy constructor and
// copy assignment operator defaulted on a later declaration are evaluated:
// a call is made, around the copy of the object representation, rather
// than the copy alone (CLANG-930).  union-defaulted-assign-contract-
// constexpr.cpp checks the same in constant evaluation.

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
