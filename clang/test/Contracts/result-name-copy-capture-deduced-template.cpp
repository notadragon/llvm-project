// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -emit-llvm -o /dev/null %s

// A lambda in the postcondition of a function template with a deduced return
// type may capture the result name by copy ([r] or [=]), as in a function
// that is not a template (result-name-copy-capture-deduced.cpp): a
// specialization's contracts are substituted before its return type is
// deduced, so a lambda in the predicate is dependent until the predicate is
// rebuilt with the deduced type (notadragon_wg21 DECISIONS.md E228.3, E231;
// CLANG-965).  Also for a generic lambda's call operator, whose contracts
// may be substituted before its body.

template <class T> auto h(T t) post(r : [r] { return r > 0; }()) { return t; }
template <class T> auto k(T t) post(r : [=] { return r > 0; }()) { return t; }
int use() { return h(1) + k(2) + static_cast<int>(h(3L)); }

// The capture is of the deduced type, and the postcondition is evaluated.
template <class T>
constexpr auto c(T t) post(r : [r] {
  static_assert(__is_same(decltype(r), T));
  return r == 2;
}()) {
  return t;
}
static_assert(c(2) == 2);
static_assert(c(2L) == 2);

// A nested lambda, and a capture beside it.
template <class T>
constexpr auto n(const T t)
    post(r : [r, t] { return [r] { return r; }() == t; }()) {
  return t;
}
static_assert(n(5) == 5);

auto gl = [](auto x) post(r : [r] { return r > 0; }()) { return x; };
int use_gl() { return gl(1); }

// expected-no-diagnostics
