// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -Wno-unused-value -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-637).  A by-value parameter named as the object expression of
// a discarded member access in a postcondition is not odr-used, so it need
// not be const ([basic.def.odr]: the potential results of a member access
// naming a non-static data member include those of its object expression;
// [dcl.contract.func]).  Clang rejects the three marked lines ("parameter 's'
// referenced in contract postcondition must be declared const").  When they
// are accepted, the XFAIL becomes an XPASS, the signal to close the bug.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-postcondition-discarded-member-access.C
// in the gnu_gcc fork, which GCC fails too (GCC-650).  Found by the EDG fork's
// sema/postcondition_discarded_params test.

struct S { int m; bool ok() const; };
struct T { S in; };

void mem(S s) post((s.m, true)) {}                    // OK
void mem_void(S s) post(((void)s.m, true)) {}         // OK
void mem_nested(T t) post((t.in.m, true)) {}          // OK
void whole(S s) post((s, true)) {}                    // OK
void call(S s) post((s.ok(), true)) {}  // expected-error {{parameter 's' referenced in contract postcondition must be declared const}} expected-note {{declared here}}
