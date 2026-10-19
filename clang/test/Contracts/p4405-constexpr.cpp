// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -fcontract-configuration-file=%S/p4405-constexpr.json -emit-llvm-only -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -fcontract-configuration-file=%S/p4405-constexpr.json -emit-llvm-only -fexperimental-new-constant-interpreter -verify %s
// expected-no-diagnostics

// P4405: constant evaluation skips a prove or diagnose evaluation, as it
// does an ignore one: a false predicate is not evaluated, so the constant
// expression does not fail.  Here prove applies to constant evaluation only
// and ignore at run time, so nothing is diagnosed at all.  Both constant
// evaluators.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-constexpr.C

constexpr int f(int x) pre(x > 0) post(r: r > 0)
{
  contract_assert(x > 0);
  return x;
}

static_assert(f(-1) == -1);
constexpr int v = f(-2);
static_assert(v == -2);

int use(int x) { return f(x); }
