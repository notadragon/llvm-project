# CLANG-495: P3100 array bounds: `a[N]++` and `++a[N]` (index equal to the bound) are not reported

**Kind:** defect (missed check)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-13)
**Affects:** `-fcontracts-p3100` bounds checks (and stock
`-fsanitize=array-bounds`); an increment or decrement of an array element
whose index equals the array bound
**Workaround:** none
**GCC:** correct (reports all three accesses)

## Symptom

[`p3100-oob-incdec.cpp`](p3100-oob-incdec.cpp) with
[`p3100-oob-incdec.json`](p3100-oob-incdec.json) (every implicit assertion at
observe): `struct S { int a[4]; int guard; }`, index `i == 4`.

| CASE | expression | Clang | GCC |
|---|---|---|---|
| 1 | `s.a[i] = 1` (control) | `reported=1 guard=0` | `reported=1 guard=0` |
| 2 | `s.a[i]++` | `reported=0 guard=1` | `reported=1 guard=0` |
| 3 | `++s.a[i]` | `reported=0 guard=1` | `reported=1 guard=0` |
| 4 | `&s.a[i]` (one past: must not report) | `reported=0` | `reported=0` |

The unreported write lands in `guard`.  Stock `-fsanitize=array-bounds`
(`compilers/clang-trunk`, C) has the same hole: CASE 1 reports
`index 4 out of bounds for type 'int[4]'`, CASE 2 and 3 are silent.

## Cause

`CodeGenFunction::EmitArraySubscriptExpr` (`clang/lib/CodeGen/CGExpr.cpp`)
allows index == bound (the legal one-past address) unless its `Accessed`
argument is set, and only `EmitCheckedLValue` sets it.
`ScalarExprEmitter`'s `VisitUnaryPreInc`/`PostInc`/`PreDec`/`PostDec`
(`CGExprScalar.cpp`) take the operand's lvalue with plain `EmitLValue` before
calling `EmitScalarPrePostIncDec`.  This is upstream code; P3100 routes
the stock check.

Fix direction: take the inc/dec operand with `EmitCheckedLValue(...,
TCK_Store)`, which also fixes the stock sanitizer.  Upstream: the stock half is
llvm/llvm-project#215699 ("array-bounds misses off-by-one accesses: Accessed is
not threaded through lvalue emission", open; searched 2026-09-25), with the
candidate fix in PR #218775.

## Watch test

`clang/test/Contracts/OpenBugs/p3100-oob-incdec.cpp` (XFAIL, with its
`.json`; the store and one-past cases are controls), mirrored in the GCC fork
by the expected pass `g++.dg/contracts/cpp26/open-bug-p3100-oob-incdec.C`.
