# CLANG-603: A redeclaration repeating a contract that contains a lambda is rejected as differing

**Kind:** defect (rejects valid)
**Status:** Open -- found 2026-09-26
**Affects:** any redeclaration (out-of-line member definition, or a second
declaration of a function or function template) whose contract repeats,
token for token, a predicate containing a lambda-expression, captureless or
not.  A capturing lambda on a qualified out-of-line declarator crashes
first (CLANG-602)
**Workaround:** omit the contract on the redeclaration (a redeclaration
need not repeat it)
**GCC:** also rejects every form except a non-template one whose predicate
constant-folds (`void D::h(int x) pre([] { return true; }())`), which it
accepts (GCC-611 in that fork, stock too); stock Clang has no contracts

## Symptom

[`redecl-contract-lambda.cpp`](redecl-contract-lambda.cpp):

```
struct D { void h(int x) pre([] { return true; }()); };
void D::h(int x) pre([] { return true; }()) {}

error: method out-of-line definition differs in contract specifier sequence
note: in contract specified here
note: contract previously specified with a non-equivalent condition
```

One error per redeclaration (three in all; "function redeclaration
differs" for the function template).

[dcl.contract.func] requires the two function-contract-specifier-seqs to
be the same, defined via [basic.def.odr]: a lambda-expression in the same
position of two token-identical definitions is equivalent there, unlike
[temp.over.link]p5, which governs only signatures.

## Cause

The redeclaration check in `clang/lib/Sema/SemaContract.cpp` (the `DK_Cond`
case before `err_function_different_contract_seq`) compares conditions with
`ASTContext::hasSameExpr`, which profiles with `ProfileLambdaExpr` false,
so `StmtProfiler::VisitLambdaExpr` (`clang/lib/AST/StmtProfile.cpp`) hashes
the lambda's closure class decl: two distinct lambdas never match.
`ProfileLambdaExpr = true` (as `isSameConstraintExpr` uses) is not enough
either -- it hashes the captures and the call operator's signature with
`SkipBody`, so `[] { return true; }` and `[] { return false; }` would match.

Fix direction: for contract sameness, compare lambdas structurally
including the call operator body (e.g. an ODRHash of the call operator
without `SkipBody`, with parameters and captures matched positionally), or
compare the two contracts' token sequences, which is what [basic.def.odr]
specifies.

## Watch test

`clang/test/Contracts/OpenBugs/redecl-contract-lambda.cpp` (XFAIL,
expected-no-diagnostics).  Mirrored in the GCC fork by
`g++.dg/contracts/cpp26/open-bug-redecl-contract-lambda-template.C`
(GCC-611, xfail `dg-bogus`; `D::h` an expected pass there).
