// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-502 in this fork's open-issues/; GCC has it too): an
// unqualified call in a constructor precondition or destructor postcondition
// is ill-formed only "if overload resolution selects a non-static member
// function" ([over.call.func]/3).  Sema::BuildImplicitMemberExpr diagnoses
// any implicit member reference there before overload resolution, so a call
// that selects the static member of a mixed overload set is rejected.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-ctor-pre-static-overload.C

struct S {
  bool mixed(int) const;
  static bool mixed(double);
  static bool sf(int);
  S(short) pre(sf(1));
  S(char) pre(mixed(1.0));
  ~S() post(mixed(1.0));
};
