// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-44 in this fork's open-issues/): after a malformed
// postcondition capture such as `post[1]', the capture parser reports the
// error and abandons the contract, leaving the parenthesized predicate to be
// parsed outside the parameter scope, where it adds a spurious "use of
// undeclared identifier 'x'".
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-postcondition-capture-error-recovery.C,
// which pins that GCC does not complain about `x'.

int k(int x) post[1](x > 0); // expected-error {{expected identifier}}
