// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s
// RUN: not %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null %s
// XFAIL: *

// WATCH (CLANG-927 in this fork's open-issues/).  A function's
// preconditions and postconditions are not its function-body, so an
// immediate invocation in them does not make it immediate-escalating; a
// call to a consteval function with a non-constant argument there is
// ill-formed, in a template specialization as in a plain constexpr
// function (notadragon_wg21 DECISIONS.md E243 item 1a; the EDG front end
// agrees).  The plain function is diagnosed; the specializations are
// accepted, and CodeGen then asserts ("trying to emit a call to an
// immediate function").  The second RUN line asks for a clean failure
// ('not' fails on a crash).  When both are diagnosed, this XFAIL becomes an
// XPASS, the signal to close the bug.

consteval int ce(int x) { return x; }
constexpr int nt(int x) pre(ce(x) > 0) { return x; } // expected-error {{call to consteval function 'ce' is not a constant expression}}
template <class T> constexpr int in_pre(T x) pre(ce(x) > 0) { return x; } // expected-error {{call to consteval function 'ce' is not a constant expression}}
template <class T> constexpr int in_post(T x) post(r : ce(r) > 0) { return x; } // expected-error {{call to consteval function 'ce' is not a constant expression}}
int rt(int v) { return in_pre(v) + in_post(v); }
