// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-663 in this fork's open-issues/): a P3098 capture with
// its ellipsis on the wrong side of the name -- `[...xs]` with no
// initializer, or `[y... = xs]` with one -- is accepted, where D3098R3's
// grammar and a lambda's reject both.

template <class... T>
int bad(T... xs) post [...xs] (((xs > 0) && ...)) { return 0; } // expected-error {{ellipsis in pack capture must appear after the name of the capture}}
template <class... T>
int bad3(T... xs) post [y... = xs] (((y > 0) && ...)) { return 0; } // expected-error {{ellipsis in pack init-capture must appear before the name of the capture}}
