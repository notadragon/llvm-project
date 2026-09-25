// RUN: %clang_cc1 -std=c++26 -fcontracts -fexperimental-new-constant-interpreter -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-52 in this fork's open-issues/): the bytecode constant
// interpreter (clang/lib/AST/ByteCode/) has no support for function contract
// assertions.  It skips a precondition or postcondition entirely, so a
// violated one in a constant evaluation is accepted instead of making the
// initializer non-constant.  The default evaluator diagnoses both.  The
// contract_assert shape is bytecode-contract-assert.cpp.
//
// No GCC mirror: GCC has one constant evaluator.

constexpr int f(int x) pre(x > 10) { return x; } // expected-error {{contract failed during execution of constexpr function}}
constexpr int c = f(5); // expected-error {{constexpr variable 'c' must be initialized by a constant expression}} expected-note {{in call to 'f(5)'}}

constexpr int g(int x) post(r : r > 10) { return x; } // expected-error {{contract failed during execution of constexpr function}}
constexpr int d = g(5); // expected-error {{constexpr variable 'd' must be initialized by a constant expression}} expected-note {{in call to 'g(5)'}}
