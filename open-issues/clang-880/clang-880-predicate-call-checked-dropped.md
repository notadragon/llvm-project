# CLANG-880: in a checked predicate, the analysis evaluation at a call is lost at -O1 and up

**Status:** Open -- filed 2026-10-31
**Kind:** defect (an evaluation with prove is never diagnosed)
**Upstream:** `--` (contracts are not upstream in Clang)
**Provenance:** ours: the P4405 proof shadow's assumption regions and
diagnostics (S2-Clang, `47ae72e72f42`); stock Clang has no P4405
**Affects:** `-fcontracts-prove-shadow` with `-fcontracts-prove-assume`
(both implied by `-fcontracts-p4405`) at -O1 and up;
`DiagnoseCallerSideProvingContracts` and `diagnoseUnprovenContract`
(`clang/lib/CodeGen/CGContracts.cpp`), `takeShadowDiagnostic`
(`ContractProveShadow.cpp`)
**Workaround:** `-fno-contracts-prove-assume`, or -O0
**Measured:** 2026-10-31, this branch's install of `61a490c35c11` (the
Space's build; head `b4503707db46` adds only tracker commits), by hand
**Watch test:**
[`OpenBugs/p4405-predicate-call-checked-dropped.cpp`](../../clang/test/Contracts/OpenBugs/p4405-predicate-call-checked-dropped.cpp)

## Reproducer

```c++
int g(int x) pre(x != 0);
int g(int x) { return 10 / x; }
int f6(int y) {
  contract_assert(g(y) != 7);   // g's precondition not provable
  return y;
}
int f7(int y) {
  contract_assert(g(0) != 7);   // g's precondition always false
  return y;
}
```

`clang++ -std=c++26 -fcontracts -fcontracts-p4405
-fcontract-evaluation-semantic=enforce -fcontract-analysis-semantic=prove
-c`: at -O0 the analysis evaluations of g's precondition at the calls in
the two checks are diagnosed ("contract assertion cannot be proven" at
`g(y)`, "contract predicate is always false" at `g(0)`); at -O2 neither is
(only f6's own assertion is, and f7's is proven through the undefined
behaviour of `10 / 0`).  `-fno-contracts-prove-assume` reports them at -O2.

## Root cause

The assertion's own analysis evaluation comes first
(`EmitContractStmtAsFullStmt`) and is deferred to the proof shadow; under
`-fcontracts-prove-assume` it leaves an assumption region in the real
function, which emits the predicate.  The call `g(y)` emitted there runs
`DiagnoseCallerSideProvingContracts`, and `diagnoseUnprovenContract`
enters (g's precondition, the call) in `DiagnosedUnprovenContracts`
before the strategies drop the evaluation as one met while a predicate is
emitted (`proveByShadow` declines, `takeShadowDiagnostic` swallows it).
The runtime check then emits the same `CallExpr`, and its evaluation --
one the program does make -- is skipped as already diagnosed.
