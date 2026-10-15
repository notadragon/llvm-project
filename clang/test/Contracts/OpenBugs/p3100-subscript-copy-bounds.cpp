// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.add.out.of.bounds.known.subscript:noexcept_observe \
// RUN:   %libcxx_flags -o %t.sub
// RUN: %t.sub | FileCheck %s --check-prefix=SUB
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w -O2 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.add.out.of.bounds.known.subscript:noexcept_observe \
// RUN:   %libcxx_flags -o %t.sub2
// RUN: %t.sub2 | FileCheck %s --check-prefix=SUB
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.invalid.known:noexcept_observe \
// RUN:   %libcxx_flags -o %t.inv
// RUN: %t.inv | FileCheck %s --check-prefix=INV
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -w -O2 \
// RUN:   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.invalid.known:noexcept_observe \
// RUN:   %libcxx_flags -o %t.inv2
// RUN: %t.inv2 | FileCheck %s --check-prefix=INV
// XFAIL: *

// OPEN BUG (CLANG-773 in this fork's open-issues/).
//
// Clang reports the class copies under
// ub:expr.unary.dereference.invalid.known: the qualification conversion of
// the copy's source hides the subscript from EmitCheckedLValue, so it is
// emitted as an unaccessed one.  When fixed, this XFAIL becomes an XPASS.
//
// P3100: a class copied from the element one past the end of an array of
// known bound (`S s2 = sa[N]`, `s = sa[N]`, by value) reads it, so it is
// ub:expr.add.out.of.bounds.known.subscript, as a read of a scalar element
// and a store to the element are, reported once.  An element in range is
// not reported.  An empty class copied from or stored to the element
// (`E e2 = ea[N]`, `ea[N] = e`) is pinned as it is,
// ub:expr.unary.dereference.invalid.known and .known.subscript; which leaf
// it should be is DECISIONS.md E95 (CLANG-774).

#include <contracts>
#include <cstdio>
namespace cs = std::contracts;

static int reports;
void handle_contract_violation(const cs::contract_violation &v) {
  if (v.kind() == cs::assertion_kind::implicit)
    ++reports;
}

struct E {};
struct S { int a, b; };

#define NI __attribute__((noinline))
S sa[2];
E ea[2];
int ia[2];
NI void sbyval(S) {}
NI void scopy(int i) { S s2 = sa[i]; (void)s2; }
NI void sfrom(int i, S &s) { s = sa[i]; }
NI void sarg(int i) { sbyval(sa[i]); }
NI void sstore(int i, S &s) { sa[i] = s; }
NI int iread(int i) { return ia[i]; }
NI void ecopy(int i) { E e2 = ea[i]; (void)e2; }
NI void estore(int i, E &e) { ea[i] = e; }

#define COUNT(name, ...)                                                       \
  do {                                                                         \
    int before = reports;                                                      \
    __VA_ARGS__;                                                               \
    std::printf(name " %d\n", reports - before);                               \
  } while (0)

int main() {
  volatile int one = 1, two = 2;
  S s{};
  E e;
  COUNT("scopy", scopy(two));
  COUNT("sfrom", sfrom(two, s));
  COUNT("sarg", sarg(two));
  COUNT("sstore", sstore(two, s));
  COUNT("iread", iread(two));
  COUNT("ecopy", ecopy(two));
  COUNT("estore", estore(two, e));
  COUNT("inrange", scopy(one); sfrom(one, s); sarg(one); sstore(one, s);
        iread(one); ecopy(one); estore(one, e));
  return 0;
}

// SUB: scopy 1
// SUB-NEXT: sfrom 1
// SUB-NEXT: sarg 1
// SUB-NEXT: sstore 1
// SUB-NEXT: iread 1
// SUB-NEXT: ecopy 0
// SUB-NEXT: estore 1
// SUB-NEXT: inrange 0

// INV: scopy 0
// INV-NEXT: sfrom 0
// INV-NEXT: sarg 0
// INV-NEXT: sstore 0
// INV-NEXT: iread 0
// INV-NEXT: ecopy 1
// INV-NEXT: estore 0
// INV-NEXT: inrange 0
