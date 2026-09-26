# CLANG-508: A dependent condition in `[[clang::contract_semantic]]` / `[[clang::contract_message]]` is rejected

**Kind:** defect (rejects valid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-14)
**Affects:** `-fcontracts`; the optional second (condition) argument of the
Clang contract statement attributes, when it depends on a template parameter
**Workaround:** none short of specializing by hand
**GCC:** not applicable (GCC has no such attributes)

## Symptom

[`contract-attr-dependent-condition.cpp`](contract-attr-dependent-condition.cpp):

```
template <bool B> void f(int x) pre [[clang::contract_semantic("observe", B)]] (x > 0) {}
  error: 'clang::contract_semantic' attribute requires an integer constant
template <bool B> void g(int x) { contract_assert [[clang::contract_message("m", B)]] (x > 0); }
  error: 'clang::contract_message' attribute requires an integer constant
```

## Cause

`checkBoolArg` (`clang/lib/Sema/SemaStmtAttr.cpp`), called from
`handleContractSemanticAttr` and `handleContractMessageAttr`, calls
`getIntegerConstantExpr` with no `isValueDependent()` check, and the
attributes (`Attr.td` `ContractSemantic` / `ContractMessage`) store only the
folded `bool`, so there is nothing to substitute later.

Fix direction: store the condition expression when it is value-dependent and
evaluate it when `TreeTransform` rebuilds the contract statement's
attributes on instantiation.

## Watch test

`clang/test/Contracts/OpenBugs/contract-attr-dependent-condition.cpp` (XFAIL).
No GCC mirror: GCC has no counterpart attributes.
