// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-group-evaluation-semantic=observe -fcontract-evaluation-semantic=enforce -ast-dump %s > %t.out 2>&1 || true
// RUN: FileCheck %s < %t.out
// XFAIL: *

// OPEN BUG (CLANG-56 in this fork's open-issues/): -fcontract-group-evaluation-semantic=
// is documented as group:semantic, but ContractOptions::addUnparsedContractGroup
// also takes a bare semantic and makes it the catch-all default, which then
// overrides -fcontract-evaluation-semantic= whichever of the two comes last
// on the command line.  Either fix passes: the later
// -fcontract-evaluation-semantic= wins (the contract dumps as enforce), or
// the bare form is rejected as GCC rejects it.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-bare-group-semantic.C
// (expected pass: GCC rejects the bare form).

// CHECK: {{contract_assert enforce|error: .*observe}}

void f() { contract_assert(false); }
