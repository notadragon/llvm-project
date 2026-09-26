# CLANG-509: A variable declared in a GNU statement expression in a predicate is constified

**Kind:** defect (rejects valid; extension, low priority)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-15)
**Affects:** `-fcontracts`; a local declared inside a statement expression
(`({ ... })`) that is part of a `contract_assert` predicate
**Workaround:** move the computation into a lambda or a function
**GCC:** correct (accepts)

## Symptom

[`stmt-expr-local-constified.cpp`](stmt-expr-local-constified.cpp):

```
void f() { contract_assert(__extension__({ int i = 0; ++i; }) > 0); }
Clang: error: cannot assign to variable 'i' because it is considered 'const'
       inside of a contract
```

`i` is declared inside the predicate, so [expr.prim.id.unqual]'s "variable
declared outside of C" does not apply.

## Cause

`Sema::getContractConstification` (`clang/lib/Sema/SemaContract.cpp`)
decides "declared inside the predicate" with a DeclContext proxy: an entity
is predicate-local only if its DeclContext is strictly enclosed by the
contract's `ContextAtPush`.  A statement expression opens no DeclContext, so
`i`'s context is the enclosing function -- equal to `ContextAtPush` for a
body `contract_assert` -- and it is treated like a local of the function.

Fix direction: decide "declared inside C" by scope (the variable's `Scope`
lies within the contract's scope) rather than by DeclContext.

## Watch test

`clang/test/Contracts/OpenBugs/stmt-expr-local-constified.cpp` (XFAIL),
mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-stmt-expr-local-constified.C`.
