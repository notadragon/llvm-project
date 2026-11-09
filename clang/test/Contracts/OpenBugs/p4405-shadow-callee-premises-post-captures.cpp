// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fcontracts-p4405 -fcontract-evaluation-semantic=prove -O2 -emit-llvm-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-913 in this fork's open-issues/).
//
// D4405's callee premise copies: g's premise copy assumes g's postcondition,
// whose capture (P3098) is emitted only where the postcondition is checked;
// the compiler stops with "DeclRefExpr for Decl not entered in
// LocalDeclMap?".  Once fixed, g's postcondition is merely unproven.

int cap(int x);
int g(int x) pre(x > 0) post [c = cap(x)] (r: r > c) { return x; }
// expected-error@-1 {{contract assertion cannot be proven}}
// expected-note@-2 {{the predicate of the contract assertion}}

int use(int y) { return g(y); } // expected-error {{contract assertion cannot be proven}}
