// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
// RUN: %clang_cc1 -std=c++26 -fcontracts -emit-module-interface \
// RUN:   %t/noninline.cppm -o %t/noninline.pcm -verify
// RUN: %clang_cc1 -std=c++26 -fcontracts -emit-module-interface \
// RUN:   %t/inline.cppm -o %t/inline.pcm -verify
// RUN: %clang_cc1 -std=c++26 -fcontracts -emit-module-interface \
// RUN:   -I%t %t/gmf.cppm -o %t/gmf.pcm -verify
// XFAIL: *

// WATCH (CLANG-966 in this fork's open-issues/).  The contents of a
// function contract specifier have the properties of an inline function's
// body, whether or not the function is inline, so for TU-locality they are
// treated as inline (notadragon_wg21 DECISIONS.md E255): a lambda in the
// contract of an exported function, inline or not, is not a TU-local
// entity and naming the function is not an exposure.  Today
// -WTU-local-entity-exposure warns on the first two units (the check
// CLANG-956 added under E235); the global-module-fragment shape is
// accepted already and rides along.  When no unit warns, this XFAIL
// becomes an XPASS, the signal to close the bug and reverse the lambda
// half of module-contract-lambda-exposure.cpp.

//--- noninline.cppm
// expected-no-diagnostics
export module M;
export int f(int x) pre([x] { return x > 0; }());
export int g(int x) pre([x] { return x > 0; }()) { return x; }

//--- inline.cppm
// expected-no-diagnostics
export module N;
export inline int h(int x) pre([x] { return x > 0; }()) { return x; }

//--- h.h
inline int k(int x) pre([x] { return x > 0; }()) { return x; }

//--- gmf.cppm
// expected-no-diagnostics
module;
#include "h.h"
export module G;
export using ::k;
export inline int u(int x) { return k(x); }
