// RUN: %clang_cc1 -std=c++26 -triple x86_64-unknown-linux-gnu -fcxx-exceptions -fexceptions -fcontracts -fcontracts-p3100 -fprofile-instrument=clang -fcoverage-mapping -fcoverage-mcdc -emit-llvm %s -o - | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-496 in this fork's open-issues/): under -fcontracts-p3100,
// GenerateCode emits a value-returning function's function-try-block by hand
// instead of through EmitFunctionBody and loses maybeCreateMCDCCondBitmap(),
// so g gets no MC/DC condition bitmap while its coverage mapping still has the
// decision region, and `llvm-cov show -show-mcdc' fails an assertion
// (BitVector "Out-of-bounds Bit access." in MCDCRecordProcessor).
//
// Mirror: gcc/testsuite/g++.dg/gcov/open-bug-p3100-fn-try-block-coverage.C,
// an expected pass (GCC has no MC/DC form of this; it pins the coverage).

int g(int a, int b) try {
  if (a && b)
    return 1;
  return 2;
} catch (...) {
  return 3;
}

// CHECK-LABEL: define {{.*}}@_Z1gii(
// CHECK: %mcdc.addr = alloca i32
// CHECK-LABEL: define {{.*}}@main(
int main() { return g(1, 0) == 2 ? 0 : 1; }
