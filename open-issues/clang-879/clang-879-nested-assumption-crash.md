# CLANG-879: the proof shadow crashes on a caller-side precondition whose predicate calls a function with a precondition

**Status:** Open -- filed 2026-10-31
**Kind:** defect (an assertion failure, or a crash in a release build
without assertions)
**Upstream:** `--` (contracts are not upstream in Clang)
**Provenance:** ours: the P4405 proof shadow's assumption regions
(S2-Clang, `47ae72e72f42`); stock Clang has no P4405
**Affects:** `-fcontracts-prove-shadow` with `-fcontracts-prove-assume`
(both implied by `-fcontracts-p4405`) at -O1 and up;
`foldPlaceholders` in `clang/lib/CodeGen/ContractShadowDecide.cpp`, and
`placeShadowObligation` / `emitContractShadowPredicate` in
`ContractProveShadow.cpp`
**Workaround:** `-fno-contracts-prove-assume`
**Measured:** 2026-10-31, this branch's install of `61a490c35c11` (the
Space's build; head `b4503707db46` adds only tracker commits), by hand
**Watch test:**
[`OpenBugs/p4405-nested-assumption-crash.cpp`](../../clang/test/Contracts/OpenBugs/p4405-nested-assumption-crash.cpp)

## Reproducer

```c++
int g(int x) pre(x != 0);
int g(int x) { return 10 / x; }
int f(int y) pre(g(y) > 0) { return y; }
int caller(int y) { return f(y); }
```

`clang++ -std=c++26 -fcontracts -fcontracts-p4405 -O2
-fcontract-evaluation-semantic=enforce -fcontract-analysis-semantic=prove
-c` (or `observe`, or `-O1`):

```
clang++: llvm/include/llvm/IR/BasicBlock.h:238: const llvm::Instruction*
llvm::BasicBlock::getTerminator() const: Assertion `hasTerminator() &&
"cannot get terminator of non-well-formed block"' failed.
```

`-O0`, `-fno-contracts-prove-assume` and runtime `ignore` do not crash.

## Root cause

f's runtime check, in f's body, calls `g(y)`, so the analysis evaluation
of g's precondition at that call is an obligation, deferred to f's proof
shadow; under `-fcontracts-prove-assume` the real function f gets its
assumption region, `if (__clang_contract_proven(id_g)) { y != 0;
llvm.assume }`.  In `caller`, f's caller-side precondition is deferred too,
and its assumption region emits f's predicate, `g(y) > 0`.  The call
`g(y)` there is the same `CallExpr` as in f's check, so
`DiagnoseCallerSideProvingContracts` finds the deferred obligation
(g's precondition, that call) and `placeShadowObligation` emits its
assumption region a second time -- in `caller`, nested inside f's.

Before the module is optimized, `foldPlaceholders` replaces each
`__clang_contract_proven` call by whether its assumption is kept, and
deletes the regions left unreachable.  Neither obligation is proven
soundly, so both regions are dropped: the nested one's block is recorded
in `Dropped`, then deleted with the outer region by `DeleteDeadBlocks`,
and the loop that rejoins the code around each dropped region calls
`getSingleSuccessor()` on the deleted block.

The region should never have been emitted: an assumption's predicate is
not evaluated by the program, so nothing is to be placed at the calls in
it.
