// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3097 -fsyntax-only -verify %s
// XFAIL: *

// Watch test for an OPEN bug: a virt-specifier written AFTER a contract
// specifier is silently accepted.
//
// [class.mem.general]p11.4.1 fixes the order:
//
//   member-declarator:
//     declarator virt-specifier-seq[opt]
//         function-contract-specifier-seq[opt] pure-specifier[opt]
//     declarator requires-clause function-contract-specifier-seq[opt]
//
// so a function-contract-specifier-seq is the LAST thing before an optional
// pure-specifier, and `override` or `final` may not follow it.  We accept
// both, with no diagnostic at all.
//
// OURS, not upstream's: contracts do not exist in upstream Clang, so this is
// branch work rather than a filing.  Our GCC rejects both spellings, though
// only as a generic cascade ("expected ';' at end of member declaration",
// then "'override' does not name a type") -- and stock g++ 16.1/16.2 do the
// same, so that wording is upstream GCC's and not something we introduced.
// There is therefore no GCC mirror of this file; the GCC side is already
// correct on the verdict.
//
// The related reversal, a trailing requires-clause after a contract, we DO
// reject -- "expected function body after function declarator" -- so this is
// specifically the virt-specifier arm of the rule.
//
// Tracked as CLANG-16 in this fork's open-issues/.
//
// Found by porting our grammar tests to Chuanqi Xu's independent Clang
// contracts implementation, which diagnoses both with a dedicated message.
//
// Measured 2026-09-16 against clang cb836a455bb2.

struct Base {
  virtual void f();
  virtual void g();
};

struct Derived : Base {
  void f() pre(true) override; // expected-error {{must appear before contract specifiers}}
  void g() pre(true) final; // expected-error {{must appear before contract specifiers}}
};

// The well-formed order, as a control.  It must keep passing while the rows
// above are fixed -- a diagnostic written too broadly would take this with it,
// and then the file would fail for the wrong reason.
struct DerivedOk : Base {
  void f() override pre(true);
  void g() final pre(true);
};
