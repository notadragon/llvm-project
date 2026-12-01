// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-961 in this fork's open-issues/).  [[deprecated]] may be
// applied only to the entities [dcl.attr.deprecated] lists, and a result
// name is not a variable, so on a result name it is ignored with a warning,
// as Clang treats an inapplicable standard attribute (notadragon_wg21
// DECISIONS.md E244).  It is applied instead: a use of the result name is
// "'r' is deprecated".  result-name-attributes.cpp pins that and must flip
// with the fix.  When the attribute is ignored, this XFAIL becomes an
// XPASS, the signal to close the bug.

int g(int x) post(r [[deprecated]] : r > 0) { return x; } // expected-warning {{'deprecated' attribute ignored}}
