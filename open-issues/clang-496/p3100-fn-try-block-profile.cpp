// Under -fcontracts-p3100, GenerateCode emits a value-returning function's
// function-try-block by hand instead of via EmitFunctionBody, dropping
// incrementProfileCounter(Body) and maybeCreateMCDCCondBitmap().
// The body counter of g is never incremented: llvm-cov shows the function
// line and `return 2;' as executed 0 times though g ran once and returned 2.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3100 -fprofile-instr-generate -fcoverage-mapping p3100-fn-try-block-profile.cpp -o a && LLVM_PROFILE_FILE=a.profraw ./a && $C/bin/llvm-profdata merge a.profraw -o a.profdata && $C/bin/llvm-cov show ./a -instr-profile=a.profdata
// Control: drop -fcontracts -fcontracts-p3100 -> counts 1 / 1 / 1 on the
// function line, the `if', and `return 2;'.
// MCDC: add -fcoverage-mcdc and `llvm-cov show -show-mcdc`: llvm-cov asserts
// (BitVector "Out-of-bounds Bit access" in MCDCRecordProcessor); without
// -fcontracts-p3100 it prints the MC/DC decision region normally.
int g(int a, int b) try {
  if (a && b)
    return 1;
  return 2;
} catch (...) {
  return 3;
}
int main() { return g(1, 0) == 2 ? 0 : 1; }
