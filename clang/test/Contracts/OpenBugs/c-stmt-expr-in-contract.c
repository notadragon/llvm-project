// RUN: %clang -fcontracts-p4299 -pedantic-errors %libcxx_flags %s -o %t && %t

// Mirror of an open GCC bug (GCC-557 in that fork): GCC's C front end rejects
// a GNU statement expression that declares a local in a _Pre or _Post
// predicate ("a function-contract-specifier cannot appear on a declaration of
// non-function type"), and the parameters then become undeclared in the body.
// Clang accepts both and evaluates them; this pins that.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-stmt-expr-in-contract.c

#include <contracts.h>

int f(int x) _Pre(__extension__({ int t = x; t > 0; })) { return x; }
int g(int x) _Post(r: __extension__({ int t = r; t >= 0; })) { return x; }

int main(void) { return f(1) + g(1) - 2; }
