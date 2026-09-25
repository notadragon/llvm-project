// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3098 %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-40 in this fork's open-issues/): an init-capture pack
// `post [...c = t]' declares a pack, but the capture is not given a pack type,
// so `c...' and a fold over `c' are rejected with "pack expansion does not
// contain any unexpanded parameter packs".
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-init-capture-pack-in-predicate.C,
// which passes -- GCC accepts and runs it.

template <class... A> int sum(A... a) { return (0 + ... + a); }

template <class... T>
int f(T... t) post [...c = t] (r : sum(c...) == 3) { return 0; }

template <class... T>
int g(T... t) post [...c = t] (r : ((c > 0) && ...)) { return 0; }

int main() {
  f(1, 2);
  g(1, 2);
}
