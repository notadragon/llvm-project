// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note -fexperimental-new-constant-interpreter %S/constexpr-contract-every-violation.cpp
// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note -fexperimental-new-constant-interpreter %S/constexpr-contract-array-bound.cpp
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -fsyntax-only -verify -verify-ignore-unexpected=note -fexperimental-new-constant-interpreter %S/constexpr-contract-observe-warning-once.cpp
// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note -fexperimental-new-constant-interpreter %S/contract-constexpr-side-effect-rollback.cpp
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -fsyntax-only -verify -fexperimental-new-constant-interpreter %S/constexpr-observe-nonconstant-predicate.cpp

// The bytecode constant interpreter reports the contract violations of a
// constant evaluation as the tree evaluator does (DECISIONS.md M7-M9;
// CLANG-617): a not-constant predicate is a violation reported once the
// evaluation completes, every violation is reported at its own assertion, an
// observe warning is issued once, and what a predicate modifies is undone
// (E8).  These are the tree evaluator's own tests, run under the
// interpreter; `bin/clang/test.sh --bytecode` (lit parameter
// contracts-bytecode) runs the whole directory that way.
