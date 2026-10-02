// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -emit-llvm-only -verify %s
// expected-no-diagnostics

// A fold over a pack that a lambda captures, implicitly or explicitly, in
// the lambda's precondition.  GCC rejects or ICEs: this mirrors its watch
// tests open-bug-lambda-pre-fold-capture.C and
// open-bug-lambda-pre-fold-pack-capture.C.

template <class... Ts> int p(Ts... ts) {
  auto l1 = [=](int u) pre(((u > ts) && ...)) { return (u + ... + ts); };
  auto l2 = [ts...](int u) pre(((u > ts) && ...)) { return (u + ... + ts); };
  return l1(5) + l2(5);
}
int x = p(1, 2);
