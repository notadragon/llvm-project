// RUN: not %clang_cc1 -std=c++26 -fcontracts -fsyntax-only %s 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-638).  A precondition or postcondition whose predicate is not
// parenthesized on a namespace-scope function declaration is diagnosed
// ("expected '(' after 'pre'") and then fails an assertion in
// Declarator::clear ("Late-parsed contracts unhandled"), for any token after
// `pre`/`post` but `(` and `[`.  The member-function form recovers.  `not`
// fails on a crash, so this XFAILs; once Clang recovers, it XPASSes, the
// signal to close the bug.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/pre-without-parenthesis.C in
// the gnu_gcc fork, which passes.  Found by the EDG fork's parse/errors test.

// CHECK: error: expected '(' after 'pre'
void f(int x) pre x > 0;
