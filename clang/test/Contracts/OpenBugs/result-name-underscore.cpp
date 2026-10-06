// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-636).  A postcondition result name "_" is name-independent
// ([basic.scope.scope]: a result binding), and [basic.scope.contract]/2 only
// restricts a result-name-introducer that is not name-independent; so it may
// share the name of a parameter "_" or of a lambda's init-capture "_".  Clang
// rejects both ("declaration of result name '_' shadows parameter" / "...
// shadows lambda capture").  When this compiles, the XFAIL becomes an XPASS,
// which lit reports, and that is the signal to close the bug.  (Found from
// the EDG M16b shapes.)
//
// Mirrors: gcc/testsuite/g++.dg/contracts/cpp26/result-name-shadows-parameter.C
// (the parameter) and result-name-init-capture.C (the init-capture), which
// pass.

// expected-no-diagnostics

int h(int _) post(_ : true);
int s = [_ = 0](int y) post(_ : true) { return y; }(1);
