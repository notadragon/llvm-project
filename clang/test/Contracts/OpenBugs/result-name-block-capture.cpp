// RUN: %clang_cc1 -std=c++26 -fcontracts -fblocks -fsyntax-only -verify -verify-ignore-unexpected %s
// XFAIL: *

// WATCH (CLANG-944 in this fork's open-issues/).  With -fblocks, a block in
// a postcondition that names the result name crashes Sema (cast<VarDecl>
// on the result binding).  It must be accepted or diagnosed; this file only
// asks that it not crash (-verify-ignore-unexpected lets either outcome
// pass).  When it stops crashing, this XFAIL becomes an XPASS, the signal to
// close the bug.

int b1() post(r : ^{ return r > 0; }()) { return 1; }

// expected-no-diagnostics
