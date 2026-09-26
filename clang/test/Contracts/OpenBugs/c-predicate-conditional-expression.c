// RUN: %clang_cc1 -fcontracts-p4299 -fsyntax-only -verify %s

// Mirror of an open GCC bug (GCC-582 in that fork): a C contract predicate
// is a conditional-expression, as in C++ (ruled in DECISIONS.md I9), so a
// comma or assignment expression needs parentheses.  GCC parses a full
// expression and accepts these lines; Clang rejects them.  This pins that.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-predicate-conditional-expression.c
// in the gnu_gcc fork, which is xfail.

int g(int x) _Pre(x, 1);        // expected-error {{expected ')'}} expected-note {{to match this '('}}
int h(int x) _Post(r: r, 1);    // expected-error {{expected ')'}} expected-note {{to match this '('}}
int k(int x) _Pre(x = 1);       // expected-error {{expected ')'}} expected-note {{to match this '('}}

int f(int x) {
  _ContractAssert(x, 1);        // expected-error {{expected ')'}} expected-note {{to match this '('}}
  _ContractAssert(x = 1);       // expected-error {{expected ')'}} expected-note {{to match this '('}}
  _ContractAssert((x, 1));      // expected-warning {{left operand of comma operator has no effect}}
  return x;
}
