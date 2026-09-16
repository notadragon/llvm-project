// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// Watch test for an OPEN bug: a contract specifier written inside a typedef
// or alias DECLARATION is silently accepted and dropped.
//
// A function-contract-specifier-seq is part of a function declarator
// ([dcl.contract.func]), and a typedef-name is not a function declaration --
// [dcl.fct.def.general] requires a function definition or declaration for a
// contract to attach to, and there is nothing here to check at any call.
// Accepting it means a user writes a precondition, gets no diagnostic, and
// gets no check either.
//
// This is the worst failure shape a contract facility has: silence in both
// directions.  Compare contract-declarator-positions.cpp, where USING the
// typedef'd name as a declarator is correctly rejected -- so the rule is
// present and simply is not reached when the contract sits in the typedef
// declaration itself.
//
// BOTH compilers have it, and on GCC it is UPSTREAM's: stock g++ 16.1.0 and
// 16.2.0 accept both shapes below, measured 2026-09-16.  The mirror is
// gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-on-function-typedef.C,
// which xfails one more row than this file does -- GCC also accepts a
// contract on a function-typed PARAMETER, where Clang rejects it.
//
// Tracked as CLANG-17 in this fork's open-issues/; the GCC half is GCC-45
// (typedef) and GCC-46 (function-typed parameter) in gnu_gcc's bug-reports/.
//
// Found by porting our grammar tests to Chuanqi Xu's independent Clang
// contracts implementation, which rejects both shapes.
//
// When these start being diagnosed the XFAIL becomes an XPASS, which lit
// reports, and that is the signal to close it.

// The two silent rows.  Nothing at all is reported for either today.
typedef int FTypedef(int) pre(true); // expected-error {{'pre' can only appear on a function declaration}}

// The post spelling, so a fix that only guards `pre` is still caught.
typedef int FTypedefPost(int) post(r : r > 0); // expected-error {{'post' can only appear on a function declaration}}

// NOT xfailed, and deliberately in this file next to the rows that are: the
// alias-declaration spelling IS rejected today, just not by the contract rule
// -- the contract is never recognised and `pre` is simply the wrong token
// after the type.  Keeping it here records that the two spellings of the same
// declaration diverge, and it must keep failing while the rows above are
// fixed, so a fix that makes the typedef rows pass must not silently change
// this one into something else.
using FAlias = int(int) pre(true); // expected-error {{expected ';' after alias declaration}}
