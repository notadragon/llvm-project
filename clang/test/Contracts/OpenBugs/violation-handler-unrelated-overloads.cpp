// RUN: %clangxx -std=c++26 -fcontracts %libcxx_flags -fsyntax-only -Xclang -verify %s
// REQUIRES: contracts-libcxx
// XFAIL: *

// WATCH (CLANG-958 in this fork's open-issues/).  [dcl.fct.def.replace]
// constrains only a declaration of the replaceable violation handler
// itself, ::handle_contract_violation(const contract_violation&).  A global
// function of that name with another parameter list is an unrelated
// overload and is valid; the name is not reserved (notadragon_wg21
// DECISIONS.md E239).  Clang rejects each ("must return 'void'", "must have
// a single parameter of type ...").  A declaration with the replaceable
// parameter list stays checked: a wrong return type is still an error.
// violation-handler-signature-wording.cpp pins the rejections and must
// flip with the fix.  When the overloads are accepted, this XFAIL becomes
// an XPASS, the signal to close the bug.

#include <contracts>

using std::contracts::contract_violation;

int handle_contract_violation(int);
void handle_contract_violation(double, int);
void handle_contract_violation();
void handle_contract_violation(const contract_violation &, int);
void handle_contract_violation(contract_violation &);

// Still the replaceable function's parameter list: diagnosed.
int handle_contract_violation(const contract_violation &); // expected-error {{'::handle_contract_violation' must return 'void'}}
