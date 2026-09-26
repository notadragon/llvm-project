// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t

// Expected pass, mirroring GCC's open bug (GCC-504 in that fork's
// bug-reports/): a hidden friend defined in a class template with a
// precondition.  GCC crashes (predicate naming a member through a parameter)
// or rejects the unsubstituted predicate (parameter only) when the friend is
// instantiated.  Clang instantiates and checks both; this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-hidden-friend-template-pre.C
// and open-bug-hidden-friend-template-pre-param.C.

#include <contracts>

static int handled = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++handled;
}

template <class T> struct TS {
  friend void tg(TS s) pre(s.m > 0) {}
  T m;
};

template <class T> struct S {
  friend void fr2(S, T t) pre(t > 0) {}
};

int main() {
  tg(TS<int>{1});
  fr2(S<int>{}, 1);
  if (handled != 0)
    __builtin_abort();
  tg(TS<int>{0});
  fr2(S<int>{}, 0);
  if (handled != 2)
    __builtin_abort();
}
