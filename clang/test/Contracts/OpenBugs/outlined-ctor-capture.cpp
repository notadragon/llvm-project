// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=enforce %libcxx_flags -o %t && %t

// Mirror of an open GCC bug (GCC-535 in that fork): with
// -fcontract-checks-outlined, GCC crashes on any constructor postcondition
// with a capture, with or without a virtual base.  Clang has no outlined
// mode; this pins that both shapes compile and check correctly.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-outlined-ctor-capture.C
// and open-bug-outlined-vbase-ctor-capture.C

static int inits = 0;
int init(int x) { ++inits; return x; }

struct A {
  int v;
  A(int x) post [c = init(x)] (c == 1) : v(x) {}
};

struct V {};
struct B : virtual V {
  int v;
  B(int x) post [c = init(x)] (c == v) : v(x) {}
};

int main() {
  A a(1);
  B b(1);
  if (a.v != 1 || b.v != 1 || inits != 2)
    __builtin_abort();
}
