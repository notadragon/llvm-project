// RUN: not %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null %s
// XFAIL: *

// WATCH (CLANG-940 in this fork's open-issues/).  A naked function has no
// prologue in which a contract assertion could be evaluated, and its
// parameters cannot be named in it.  A precondition on one is accepted
// without a diagnostic and CodeGen then hits an UNREACHABLE ("DeclRefExpr
// for Decl not entered in LocalDeclMap?").  It must be diagnosed; the RUN
// line asks for a clean failure ('not' fails on a crash).  When it is
// diagnosed, this XFAIL becomes an XPASS, the signal to close the bug.

__attribute__((naked)) void f(int x) pre(x > 0) {
  __asm__("ret");
}
