// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-924 in this fork's open-issues/).  A parameter odr-used in a
// postcondition must be const on every declaration of the function
// ([dcl.contract.func]), including those that do not repeat the
// postcondition.  A non-defining redeclaration with a non-const parameter is
// diagnosed when it directly follows the declaration with the
// postcondition, and a definition is diagnosed wherever it is, but a
// non-defining redeclaration after an intermediate one that keeps the const
// is accepted.  When it is rejected, this XFAIL becomes an XPASS, the signal
// to close the bug.

int f(const int v) post(v > 0); // expected-note {{odr-used in a postcondition here}}
int f(const int m);
int f(int w); // expected-error {{parameter 'w' referenced in contract postcondition must be declared const}}
