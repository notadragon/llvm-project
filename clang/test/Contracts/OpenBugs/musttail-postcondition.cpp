// RUN: not %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null %s
// XFAIL: *

// WATCH (CLANG-926 in this fork's open-issues/).  A [[clang::musttail]]
// return in a function with a postcondition is accepted, and the
// postcondition is emitted as dead code after the tail call; the call is
// not in tail position, since the postcondition must be evaluated after it,
// so it must be rejected (GCC rejects [[gnu::musttail]] here).  A
// precondition does not stand in the way (not tested here: lit's XFAIL is
// per file).  The RUN line asks for a clean failure.  When it is rejected,
// this XFAIL becomes an XPASS, the signal to close the bug.

int g(int);
int f(int x) post(r : r > 0) {
  [[clang::musttail]] return g(x);
}
