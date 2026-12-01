// RUN: %clangxx -std=c++26 -fcontracts %s %libcxx_flags -o %t && %t
// REQUIRES: contracts-libcxx, native
// XFAIL: *

// WATCH (CLANG-923 in this fork's open-issues/).  A postcondition is
// evaluated before the parameters are destroyed ([expr.call]), but for a
// parameter the callee destroys -- a [[clang::trivial_abi]] class on the
// Itanium ABI, and every class-type parameter under the Microsoft ABI -- the
// callee runs the destructor first, so the postcondition reads a destroyed
// object and fails.  When it sees the live parameter, this XFAIL becomes an
// XPASS, the signal to close the bug.

struct [[clang::trivial_abi]] P {
  int v = 1;
  P() {}
  P(const P &o) : v(o.v) {}
  ~P() { v = -1; }
};

bool alive(const P &p) { return p.v == 1; }

__attribute__((noinline)) void f(const P p) post(alive(p)) {}
__attribute__((noinline)) int g(const P p) post(r : r == 1 && alive(p)) {
  return p.v;
}

int main() {
  f(P());
  return g(P()) == 1 ? 0 : 1;
}
