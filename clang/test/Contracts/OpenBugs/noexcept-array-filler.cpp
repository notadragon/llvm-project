// RUN: %clang_cc1 -std=c++20 -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-664 in this fork's bug-reports/): the noexcept operator
// ignores the elements an initializer list leaves to its array filler, so an
// aggregate whose array member is filled by a potentially-throwing default
// constructor is reported as non-throwing (stock Clang too; GCC as well).

struct S { S() { throw 2; } };
struct A { S s[2]; };
static_assert(!noexcept(A{}));
static_assert(!noexcept(A{{}}));
using S2 = S[2];
static_assert(!noexcept(S2{}));
