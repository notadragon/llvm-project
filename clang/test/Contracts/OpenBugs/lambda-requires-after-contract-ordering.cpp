// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-957 in this fork's open-issues/).  A lambda's
// requires-clause precedes its function contract specifiers.  Written
// after them, a function declaration gets the ordering diagnostic
// ("'requires' must appear before the function contract specifiers",
// contract-specifier-ordering.cpp); a lambda gets only "expected body of
// lambda expression" (notadragon_wg21 DECISIONS.md E237: give lambdas the
// same diagnostic).  When it does, this XFAIL becomes an XPASS, the signal
// to close the task.

template <class T> concept C = true;
auto l = []<class T>(T) pre(true) requires C<T> {}; // expected-error {{'requires' must appear before the function contract specifiers}}
