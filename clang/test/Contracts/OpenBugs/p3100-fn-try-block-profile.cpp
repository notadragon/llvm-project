// RUN: %clang_cc1 -std=c++26 -triple x86_64-unknown-linux-gnu -fcxx-exceptions -fexceptions -fcontracts -fcontracts-p3100 -fprofile-instrument=clang -fcoverage-mapping -emit-llvm %s -o - | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-496 in this fork's open-issues/): under -fcontracts-p3100,
// GenerateCode emits a value-returning function's function-try-block by hand
// instead of through EmitFunctionBody and loses incrementProfileCounter(Body),
// so the body counter (counter 1 of g) is never incremented and llvm-cov shows
// the function line and `return 2;' as executed 0 times.  Without P3100 the
// counter is there.
//
// Mirror: gcc/testsuite/g++.dg/gcov/open-bug-p3100-fn-try-block-coverage.C,
// an expected pass.

int g(int a, int b) try {
  if (a && b)
    return 1;
  return 2;
} catch (...) {
  return 3;
}

// CHECK-LABEL: define {{.*}}@_Z1gii(
// CHECK: store i64 {{.*}}@__profc__Z1gii, i32 0, i32 1)
// CHECK-LABEL: define {{.*}}@main(
int main() { return g(1, 0) == 2 ? 0 : 1; }
