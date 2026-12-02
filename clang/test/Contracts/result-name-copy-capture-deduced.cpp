// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -emit-llvm -o /dev/null %s

// A lambda in the postcondition of a function with a deduced return type
// may capture the result name by copy ([=] or [r]): the predicate is rebuilt
// after return-type deduction (notadragon_wg21 DECISIONS.md E228.3), so the
// result name's type is the deduced return type when the capture is formed
// (E231).  Until then a lambda in the predicate is dependent, as the
// predicate is (CLANG-921).  Also with a by-reference capture, and in a
// function template by reference; by copy in a function template is
// CLANG-965 (OpenBugs/result-name-copy-capture-deduced-template.cpp).

auto f() post(r : [=] { return r; }()) { return 1; }
auto g() post(r : [r] { return r > 0; }()) { return 1; }
auto k() post(r : [&] { return r > 0; }()) { return 1; }

template <class T> auto h(T t) post(r : [&] { return r > 0; }()) { return t; }
int use() { return f() + g() + k() + h(1); }

// The capture is of the deduced type.
constexpr auto c() post(r : [r] {
  static_assert(__is_same(decltype(r), int));
  return r == 2;
}()) {
  return 2;
}
static_assert(c() == 2);

// expected-no-diagnostics
