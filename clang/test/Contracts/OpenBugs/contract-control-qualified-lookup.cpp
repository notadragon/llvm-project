// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3400 -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-505 in this fork's open-issues/): the names nominated by a
// `using contract_control namespace X;' directive are found only within
// assertion-control expressions (P3400).  Qualified lookup
// (LookupQualifiedNameInUsingDirectives) does not filter the directive, so
// `::lab' is ambiguous with the contract_control-nominated L::lab and
// `N::lab' finds A::lab.  libc++'s <contracts> has such a directive for
// std::contracts::labels at global scope, so `::empty_label' is broken the
// same way in real code.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-control-qualified-lookup.C,
// an expected pass.

namespace L { int lab = 2; }
using contract_control namespace L;

namespace A { int lab = 1; }
using namespace A;
int z = ::lab;     // OK, finds A::lab only

namespace N { using contract_control namespace A; }
int w = N::lab;    // expected-error {{no member named 'lab' in namespace 'N'}}
