// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-610 in this fork's open-issues/): in a late-parsed contract
// -- a member function's, and a free function's -- modifying the result name
// through a by-reference lambda capture is rejected with the generic
// "read-only variable is not assignable" instead of the contract diagnostic
// the result name itself gets.  The intervening-scope walk that would mark the
// use as across the contract (getInterveningScopeEntries) never runs; see
// CLANG-608.
//
// No GCC mirror: GCC's diagnostic ("increment of read-only reference") has
// no contract-specific form.

int g() post(r: [&] { return ++r > 0; }()) { return 1; } // expected-error {{cannot assign to variable 'r' because it is considered 'const' inside of a contract}}

struct T { int m() post(r: [&] { return ++r > 0; }()); }; // expected-error {{cannot assign to variable 'r' because it is considered 'const' inside of a contract}}
