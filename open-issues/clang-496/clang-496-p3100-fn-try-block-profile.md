# CLANG-496: The P3100 function-try-block path drops the body's profile counter and MC/DC bitmap

**Kind:** defect (wrong code: bad profile/coverage data; llvm-cov assertion)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-14)
**Affects:** `-fcontracts-p3100` with `-fprofile-instr-generate` /
`-fcoverage-mapping` (and `-fcoverage-mcdc`); a value-returning function whose
body is a function-try-block
**Workaround:** none short of dropping `-fcontracts-p3100` for the TU
**GCC:** correct (gcov counts are the same with and without
`-fcontracts-p3100`)

## Symptom

[`p3100-fn-try-block-profile.cpp`](p3100-fn-try-block-profile.cpp):
`int g(int a, int b) try { if (a && b) return 1; return 2; } catch (...) {
return 3; }`, called once as `g(1, 0)`.  `llvm-cov show` counts:

```
                              -fcontracts-p3100    without
int g(int a, int b) try {           0                1
  if (a && b)                       1                1
  return 2;                         0                1
```

With `-fcoverage-mcdc`, `llvm-cov show -show-mcdc` fails an assertion
(`BitVector.h: Assertion 'Idx < Size && "Out-of-bounds Bit access."'`, in the
MC/DC record processing); without P3100 it prints the decision region.  In the
IR, g has no store to counter 1 (`@__profc__Z1gii`, index 1) and no
`%mcdc.addr` under P3100.

## Cause

`CodeGenFunction::GenerateCode` (`clang/lib/CodeGen/CodeGenFunction.cpp`), in
its P3100 function-try-block branch (the flow-off-the-end check), emits the
try statement itself instead of calling `EmitFunctionBody`, and so skips the
`incrementProfileCounter(Body)` and `maybeCreateMCDCCondBitmap()` that
`EmitFunctionBody` does first.

Fix direction: call both before `EnterCXXTryStmt` in that branch, or move the
flow-off hook into `EmitCXXTryStmt` behind an is-function-try-block flag.

## Watch test

`clang/test/Contracts/OpenBugs/p3100-fn-try-block-profile.cpp` (body counter)
and `p3100-fn-try-block-mcdc.cpp` (MC/DC bitmap), each an XFAIL IR FileCheck,
mirrored in the GCC fork by the expected pass
`g++.dg/gcov/open-bug-p3100-fn-try-block-coverage.C` (in `g++.dg/gcov` because
`run-gcov` needs `gcov.exp`).
