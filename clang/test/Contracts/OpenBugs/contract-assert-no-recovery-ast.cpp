// RUN: %clang_cc1 -std=c++26 -fcontracts -fno-recovery-ast -fsyntax-only -verify %s
// XFAIL: *

// WATCH (CLANG-942 in this fork's open-issues/).  With -fno-recovery-ast, an
// assertion whose predicate fails to parse reaches ContractStmt with a null
// condition and asserts in ContractStmt::setCondition.  The parse error
// alone must be reported.  When it is, this XFAIL becomes an XPASS, the
// signal to close the bug.

void f(int x) {
  contract_assert(x > ); // expected-error {{expected expression}}
}
