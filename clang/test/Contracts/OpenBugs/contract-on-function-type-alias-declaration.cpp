// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// WATCH (CLANG-952 in this fork's open-issues/).  A function declared
// through a function type alias or typedef may carry function contract
// specifiers: the declarator declares a function ([dcl.decl.general],
// [class.mem.general]), and P2900R14 says so explicitly (notadragon_wg21
// DECISIONS.md E228.1).  Only the alias itself cannot carry them
// (../contract-on-function-typedef.cpp).  Such a declaration names no
// parameters, so its predicates can name only other entities and the
// result.  It is rejected ("'pre' can only appear on a function
// declaration"; ../contract-declarator-positions.cpp pins that and flips
// with the fix).  When it is accepted, this XFAIL becomes an XPASS, the
// signal to close the bug.

using ft = int(int);
typedef int ftd(int);
bool ok();

ft f post(r : r != 0);
ftd g pre(ok());
struct S {
  ft m pre(ok()) post(r : r > 0);
};

// expected-no-diagnostics
