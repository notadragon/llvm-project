// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-660 in this fork's open-issues/): a by-reference capture
// first made from one of the lambda's own contract assertions is const in
// the lambda's body, so the body cannot modify the entity.  A use in the
// predicate is const whatever the capture is; the capture is not.  GCC
// accepts all three.

int f() {
  int t = 3;
  auto l = [&](const int u) post(u > t) { t = 5; return u; };
  auto l2 = [&](const int u) { contract_assert(u > t); t = 5; return u; };
  auto l3 = [&](const auto u) post(u > t) { t = 5; return u; };
  return l(4) + l2(4) + l3(4);
}
