// RUN: not %clang_cc1 -std=c++23 -fcontracts -Werror=c++26-extensions -fsyntax-only %s
// RUN: not %clang_cc1 -std=c++17 -fcontracts -Werror=c++26-extensions -fsyntax-only %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -Werror=c++26-extensions -fsyntax-only %s
// XFAIL: *

// WATCH (CLANG-953 in this fork's open-issues/).  Contracts used before
// C++26 with -fcontracts are an extension and draw a -Wc++26-extensions
// warning (notadragon_wg21 DECISIONS.md E228.5).  No warning is given, so
// -Werror=c++26-extensions does not fail the compilation.  When it does
// (and C++26 itself stays quiet), this XFAIL becomes an XPASS, the signal
// to close the task.

void f(const int x) pre(x > 0) post(x > 0);
void g(int x) { contract_assert(x > 0); }
