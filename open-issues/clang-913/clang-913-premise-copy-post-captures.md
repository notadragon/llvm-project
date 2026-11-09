# CLANG-913: a premise copy of a function whose postcondition has captures crashes

**Status:** open
**Kind:** defect
**Upstream:** `--` (premise copies are ours)
**Measured:** 2026-11-08, this branch at `9debd91d020e` plus PO5-Clang's
work in progress (release build, assertions enabled)
**Watch test:** `clang/test/Contracts/OpenBugs/p4405-shadow-callee-premises-post-captures.cpp`
**Found by:** PO5-Clang (D4405 follow-up program): `p4405-post-captures-prove.cpp`
started making premise copies once -O0 modules prove at the default proof
level, 2

## Symptom

```c++
int cap(int x);
int g(int x) pre(x > 0) post [c = cap(x)] (r: r > c) { return x; }
int use(int y) { return g(y); }
```

`clang -cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fcontracts-p4405
-fcontract-evaluation-semantic=prove -O2 -emit-llvm-only` stops with
"DeclRefExpr for Decl not entered in LocalDeclMap?" (an unreachable in
`CodeGenFunction::EmitDeclRefLValue`), from
`emitContractShadowAssumption` in `emitContractPremiseCopy`.  The premise
copy of `g` (made because `g`'s precondition is analyzed at a call, which
defers an obligation) assumes `g`'s postcondition, whose runtime
evaluation under `prove` is `ignore`; the assumption emits the predicate,
which names the capture `c`, but a capture is emitted only where its
postcondition is checked.  `proveByShadow` already defers nothing with
captures; `emitContractShadowAssumption` lacked the same test.

## Fix

`emitContractShadowAssumption` assumes nothing of an assertion with
captures (P3098), in proof shadows and premise copies alike.
