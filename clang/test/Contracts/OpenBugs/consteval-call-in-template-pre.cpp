// RUN: not %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null %s
// XFAIL: *

// WATCH (CLANG-927 in this fork's open-issues/).  A call to a consteval
// function with a non-constant argument in a precondition of a constexpr
// function template is accepted, and CodeGen then asserts ("trying to emit
// a call to an immediate function").  The specialization must either become
// an immediate function (the call in rt is then an error) or the
// precondition be rejected; either way the translation unit is ill-formed
// and must fail cleanly.  The RUN line asks for a clean failure ('not'
// fails on a crash).  When it fails without crashing, this XFAIL becomes an
// XPASS, the signal to close the bug.

consteval int ce(int x) { return x; }
template <class T> constexpr int in_pre(T x) pre(ce(x) > 0) { return x; }
int rt(int v) { return in_pre(v); }
