# CLANG-499: A contract_assert nested in a statement expression inside a predicate fails an assertion

**Kind:** defect (ICE)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-17; Sema,
found in passing by the CodeGen area)
**Affects:** `-fcontracts`; a contract assertion inside a GNU statement
expression in another contract assertion's predicate
**Workaround:** move the inner assertion out of the predicate
**GCC:** correct (accepts, and evaluates both assertions)

## Symptom

[`nested-assert-in-stmt-expr.cpp`](nested-assert-in-stmt-expr.cpp):
`contract_assert(({ contract_assert(x > 1); x > 0; }));`

```
clang-24: .../clang/lib/Sema/SemaContract.cpp: void
clang::Sema::PushContractScope(...): Assertion
`ContractScopeIndexMap.find(CurContext) == ContractScopeIndexMap.end()' failed.
```

GCC compiles it and runs it (rc 0); at observe, `f(1)` reports the inner
violation once.

## Cause

`Sema::PushContractScope` (`clang/lib/Sema/SemaContract.cpp`) keys the active
contract scope by `CurContext`; the nested assertion is in the same
`DeclContext` as the outer one, so its push trips the uniqueness assertion.
Were Sema to accept it, `CodeGenFunction::EmitContractStmt`
(`clang/lib/CodeGen/CGContracts.cpp`) would fail next: it keeps a single
current-contract slot and asserts "contract emission is not re-entrant".

Fix direction: key the Sema scope by the contract being parsed rather than the
context; in CodeGen, save and restore the current contract around a nested
emission (or diagnose the nesting).

## Watch test

`clang/test/Contracts/OpenBugs/nested-assert-in-stmt-expr.cpp` (XFAIL; a run
test, so a fix has to get through CodeGen too), mirrored in the GCC fork by the
expected pass `g++.dg/contracts/cpp26/open-bug-nested-assert-in-stmt-expr.C`.
