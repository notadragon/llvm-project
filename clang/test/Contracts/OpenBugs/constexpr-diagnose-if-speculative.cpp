// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -fsyntax-only -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -fsyntax-only -verify %s
// XFAIL: *

// WATCH (CLANG-929 in this fork's open-issues/).  The condition of a
// diagnose_if attribute is evaluated speculatively; when it is not a
// constant (here, because a precondition of f fails), the attribute simply
// does not fire.  A contract violation in that speculative evaluation is
// reported instead -- an error under enforce, a warning under observe.  (The
// same holds for enable_if.)  When nothing is reported, this XFAIL becomes an
// XPASS, the signal to close the bug.

constexpr int f(int x) pre(x > 0) { return x; }
void d(int x) __attribute__((diagnose_if(f(x), "", "warning")));
void g() { d(0); }

// expected-no-diagnostics
