// RUN: %clang -std=c++23 -fno-contracts-p3400 -fcontracts-p3850 -fsyntax-only -Xclang -verify %s
// XFAIL: *

// OPEN BUG (CLANG-885 in this fork's open-issues/).
//
// DECISIONS.md E175: P4451 is on when -fcontracts-p4451, P3400 or P3850 is
// on after all options, so -fcontracts-p3850 implies it although an explicit
// -fno-contracts-p3400 turns P3400 off.  Clang derives P4451 from P3400's
// final value only, so the #error below is hit.  When the rule is
// implemented the XFAIL becomes an XPASS, which lit reports.

// expected-no-diagnostics

#ifndef __clang_contracts_p4451
#error "P4451 is on"
#endif
