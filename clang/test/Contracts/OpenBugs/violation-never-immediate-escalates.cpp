// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -fsyntax-only -verify=expected,observe -verify-ignore-unexpected=note %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -fsyntax-only -verify=expected,enforce -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-960 in this fork's open-issues/).  A function is made
// immediate by an immediate invocation in it that is not a constant
// expression; a contract violation does not make an expression
// non-constant (notadragon_wg21 DECISIONS.md E225), so it never makes the
// enclosing function immediate (E243 item 2a).  Under enforce the violation
// is diagnosed as an error where the consteval call is, and
// not_escalating<int> stays an ordinary constexpr function whose address
// may be taken.  Clang escalates it instead ("cannot take address of
// immediate function 'not_escalating<int>' ... its body contains a call to
// a consteval function 'cv' and that call is not a constant expression").
// Observe already behaves.  When enforce stops escalating, this XFAIL
// becomes an XPASS, the signal to close the bug.  Reduced from EricWF's
// efcs contracts-review-20261009 constexpr-immediate-functions.cpp
// (not_escalating).

consteval int cv(int x) pre(x > 0) { return x; } // observe-warning 1+ {{contract failed}} enforce-error 1+ {{contract failed}}
template <class T> constexpr int not_escalating(T) { return cv(0); } // enforce-error 1+ {{call to consteval function 'cv' is not a constant expression}}
int (*pointer)(int) = &not_escalating<int>;
