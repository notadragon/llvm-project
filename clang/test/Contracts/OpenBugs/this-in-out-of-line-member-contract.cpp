// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// Watch test for an OPEN bug, and the most serious one on this list: `this`
// in a contract on an OUT-OF-LINE member function definition is rejected as
// "invalid use of 'this' outside of a non-static member function", and the
// rejection then trips an assertion in CheckEquivalentContractSequence.
//
// The code below is VALID.  `S::call` is a non-static member function however
// it is written, [expr.prim.this]/2 makes `this` available throughout its
// declaration, and both declarations carry the same contract, so
// [dcl.contract.func]/6 is satisfied.  Our GCC accepts it, and so does stock
// g++ 16.2.0 -- measured 2026-09-16, both rc=0.
//
// We instead emit a wrong diagnostic and then abort:
//
//   error: invalid use of 'this' outside of a non-static member function
//   Assertion `!NewDecl->getContracts()->isInvalidDecl()' failed.
//       clang/lib/Sema/SemaContract.cpp:1842
//
// The assertion is downstream of the diagnostic -- the contract is marked
// invalid, and CheckEquivalentContractSequence asserts it is not -- so the
// `this` handling is the defect and the crash is its consequence.  Fixing the
// assertion alone would leave valid code rejected.
//
// It reproduces through the DRIVER, not only through -cc1, so this is
// reachable by an ordinary user.  Our install is built with assertions on; on
// a build without them the abort is replaced by whatever an invalid contract
// does downstream, which is not obviously better.
//
// The in-class spelling of the same member is accepted, which is what makes
// this narrow enough to have gone unnoticed: our suite tests `this` in a
// contract on an in-class definition and on a constructor, never on an
// out-of-line definition.
//
// OURS, not upstream's -- contracts do not exist in upstream Clang -- so it is
// branch work rather than a filing.  There is no GCC mirror: GCC is correct
// here, so there would be nothing to watch.
//
// Tracked as CLANG-15 in this fork's open-issues/.
//
// Found by porting our grammar tests to Chuanqi Xu's independent Clang
// contracts implementation, whose declarator test covers this shape and ours
// did not.

struct S {
  int limit;
  int call(int input) const pre(this->limit >= 0);

  // Control: the in-class definition is accepted today and must stay so.
  int inclass(int input) const pre(this->limit >= 0) { return input; }
};

// expected-no-diagnostics
int S::call(int input) const pre(this->limit >= 0) { return input; }
