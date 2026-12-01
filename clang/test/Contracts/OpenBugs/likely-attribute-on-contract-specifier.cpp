// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-936 in this fork's open-issues/).  The likelihood attributes
// may be applied only to labels and statements ([dcl.attr.likelihood]); the
// attribute-specifier-seq of a function contract specifier appertains to
// the contract assertion, so [[likely]] there is ill-formed and draws a
// warning that it is ignored, in the -Wignored-attributes family
// (notadragon_wg21 DECISIONS.md E236; our GCC and EDG warn too).  It is
// accepted silently.  When both warn, this XFAIL becomes an XPASS, the
// signal to close the bug.

void f(int x) pre [[likely]] (x > 0);          // expected-warning {{likely}}
void g(const int x) post [[unlikely]] (x > 0); // expected-warning {{unlikely}}
