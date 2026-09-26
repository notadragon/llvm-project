// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-573 in this fork's open-issues/; GCC has it too): an
// assertion-control-expression "is an lvalue denoting a constexpr object
// with a deduced type initialized by its constant-expression" (D3400R5,
// [expr.contract.control]; ruled in DECISIONS.md I8: follow the wording).
// Clang makes it a prvalue of the operand.  The non-constant-operand half
// is contract-control-nonconstant.cpp; the (correct) postfix placement is
// pinned by contract-control-postfix.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-control-lvalue.C
// in the gnu_gcc fork (xfail).

#include <type_traits>
struct L { using assertion_control_object = L; int v; };
constexpr L make() { return L{3}; }

static_assert(std::is_same_v<decltype((contract_control(42))), const int &>);
static_assert(std::is_same_v<decltype((contract_control(make()))), const L &>);
constexpr const L *p = &contract_control(make());
