# CLANG-519: A function cannot be named in its own contracts

**Kind:** defect (rejects-valid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-8; also
g-c-17)
**Affects:** `-fcontracts`; a namespace-scope (non-member) function whose
precondition or postcondition names the function itself (recursion checks)
**Workaround:** route the self-call through a helper declared beforehand
(a contract-free first declaration is not an option: contracts must appear on
the first declaration)
**GCC:** correct -- accepts all shapes

## Symptom

[`self-name-in-contract.cpp`](self-name-in-contract.cpp) and
[`self-name-in-own-contract.C`](self-name-in-own-contract.C):

```
int rec(int x) pre(x == 0 || rec(x - 1) >= 0);                Clang: error: use of undeclared identifier 'rec'
int rec2(int x) pre(x == 0 || rec2(x - 1) >= 0) { ... }       Clang: same (definition)
constexpr int f(const int n) post(r : ... f(n - 1) ...) {...} Clang: same, then the static_assert fails
```

[basic.scope.pdecl]: the locus of a declaration is immediately after its
complete declarator, and [dcl.decl] `init-declarator: declarator
requires-clause_opt function-contract-specifier-seq_opt` puts the contracts
after it.  Member functions are fine; their contracts are late-parsed.

## Cause

`Parser::ParseDeclGroup` (`clang/lib/Parse/ParseDecl.cpp`) calls
`ParseContractSpecifierSequenceWithScope` before
`ParseDeclarationAfterDeclarator` / `ParseFunctionDefinition` create the decl
and push it on the scope chain.

Fix direction: attach the contracts after the decl is visible (as the
late-parsed member path does), or push the decl first.

## Watch test

`clang/test/Contracts/OpenBugs/self-name-in-own-contract.cpp` (XFAIL),
mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-self-name-in-own-contract.C`.
