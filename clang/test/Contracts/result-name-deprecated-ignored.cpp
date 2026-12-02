// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s

// [dcl.attr.deprecated] lists the entities the attribute may apply to, and a
// result name is not among them (it is not a variable), so [[deprecated]] on
// one is ignored with a warning (notadragon_wg21 DECISIONS.md E244;
// CLANG-961: it was applied, and the predicate's use warned).

int g(int x) post(r [[deprecated]] : r > 0) { return x; } // expected-warning {{'deprecated' attribute ignored}}
int h(int x) post(r [[deprecated("why")]] : r > 0) { return x; } // expected-warning {{'deprecated' attribute ignored}}
