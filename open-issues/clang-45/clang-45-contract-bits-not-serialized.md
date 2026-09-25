# CLANG-45: Contract state on existing AST nodes is never serialized

**Kind:** defect (wrong diagnostics, wrong AST after PCH/module load)
**Status:** Open -- found 2026-09-25 (review round #12, F1-clang10ae#e2)
**Affects:** any contract in a PCH or module: a template instantiated from it,
or an AST client reading it
**Workaround:** none
**GCC:** no counterpart (GCC's PCH is a memory image; nothing to lose)

## Symptom

[`contract-bits-lost-in-pch.cpp`](contract-bits-lost-in-pch.cpp): with the
header included textually, instantiating `h<int>` gives

```
error: cannot assign to variable 'x' because it is considered 'const' inside of a contract
```

Through `-include-pch` the same instantiation gives the generic
`error: read-only variable is not assignable` plus a "within contract context"
note: the pattern's `IsConstified` bit was dropped and TreeTransform copied
the cleared bit into the instantiation.  `-ast-dump` of the non-template `f`
loses the `in-contract` mark on the by-reference capture's DeclRefExpr (2 marks
textually, 0 through the PCH).

## Cause

Sema records contract state in bits on existing nodes: DeclRefExpr
`IsConstified` / `IsInContractContext` (`Stmt.h`, `DeclRefExprBitfields`),
FieldDecl `IsConstifiedCapture` (`Decl.h`), LambdaCapture
`CapturedAcrossContract` / `ContractLoc` (`LambdaCapture.h`).  None of the five
is written by `ASTStmtWriter::VisitDeclRefExpr` / `ASTDeclWriter` /
`ASTRecordWriter` lambda-capture code, nor read back by their `ASTReader`
counterparts (`grep` of `lib/Serialization/` for all five names: 0 hits).

## Watch test

`clang/test/Contracts/OpenBugs/contract-bits-lost-in-pch.cpp` (XFAIL: the
PCH `-verify` run and the `-ast-dump` FileCheck both fail).  No GCC mirror:
Clang AST state only.
