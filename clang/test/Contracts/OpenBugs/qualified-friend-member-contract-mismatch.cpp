// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// OPEN BUG (CLANG-639).  A friend declaration whose declarator-id names a member
// function of another class redeclares that member ([dcl.contract.func]),
// so its contract specifiers, if any, must be the same as the member's.
// Clang accepts the three marked mismatches silently (an out-of-class
// definition with the same mismatch is diagnosed).  Possibly the same
// friend path as CLANG-12 (two friend declarations of one function); CLANG-120
// is the task that asked for this pin.  When the mismatches are diagnosed,
// the XFAIL becomes an XPASS (the expected wording may need adjusting then).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/qualified-friend-member-contract-mismatch.C
// in the gnu_gcc fork, which passes.  Found by the EDG fork's
// sema/friend_member_redeclaration test.

struct Inner {
  void fn(int n) pre(n > 0);
  void fn3(int n) pre(n > 0);
  void fn4(int n) pre(n > 0);
  void fn5(int n);
};
struct Outer {
  friend void Inner::fn3(int m) pre(m > 0);  // OK, parameter renamed
  friend void Inner::fn4(int n);  // OK, omitted
  friend void Inner::fn(int n) pre(n < 0);  // expected-error {{function redeclaration differs in contract specifier sequence}}
  friend void Inner::fn5(int n) pre(n > 0);  // expected-error {{function redeclaration differs in contract specifier sequence}}
};

// The befriending class is complete in the contract assertions.
struct O2 {
  struct In {
    void fn(int n) pre(n > 0 && bob > 1);
    void fn2(int n) pre(n > 0);
  };
  friend void In::fn(int n) pre(n > 0 && bob > 1);  // OK
  friend void In::fn2(int n) pre(n > 1);  // expected-error {{function redeclaration differs in contract specifier sequence}}
  static int bob;
};
