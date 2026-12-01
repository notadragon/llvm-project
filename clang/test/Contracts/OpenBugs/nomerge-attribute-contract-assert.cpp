// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected %s
// XFAIL: *

// WATCH (CLANG-937 in this fork's open-issues/).  [[clang::nomerge]] on an
// assertion statement crashes Sema: the statement-attribute check walks the
// ContractStmt for calls and reaches an UNREACHABLE in StmtVisitor.  It
// should be ignored with a warning (or honoured); this file only asks that
// it not crash (-verify-ignore-unexpected lets either outcome pass).  When
// it stops crashing, this XFAIL becomes an XPASS, the signal to close the
// bug.

bool check(int);
void f(int x) { contract_assert [[clang::nomerge]] (check(x)); }
void g(int x) { contract_assert [[clang::nomerge]] (x > 0); }

// expected-no-diagnostics
