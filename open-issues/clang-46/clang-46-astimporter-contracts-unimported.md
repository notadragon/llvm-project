# CLANG-46: ASTImporter copies a source-context ContractSpecifierDecl into the destination

**Kind:** defect (crash, wrong diagnostics)
**Status:** Open -- found 2026-09-25 (review round #12, F1-clang10ae#e3, #e38)
**Affects:** every ASTImporter client given a function with contracts:
`-ast-merge`, cross-TU analysis (CTU static analyzer), LLDB expression
evaluation, clang-import-test
**Workaround:** none
**GCC:** no counterpart

## Symptom

[`astimporter-contracts-unimported.cpp`](astimporter-contracts-unimported.cpp):
merging a TU that defines `int f(int x) pre(x > 0)` and generating code
(`-emit-obj -ast-merge`) asserts:

```
SourceManager.cpp:914: ... getFileIDLoaded ...: Assertion `0 && "Invalid SLocOffset or bad function choice"' failed.
```

from `ContractStmt::getSourceText` <- `ASTContext::BuildViolationObject` <-
`CodeGenFunction::emitCheckForSemantic`.  The same merge with a plain
`int f(int x)` is clean.  Redeclaring the imported function with the same
contract (`int f(int x) pre(x > 0);`) is rejected: "function redeclaration
differs in contract specifier sequence ... previously declared without
contracts here"; redefining it segfaults in
`Sema::CheckEquivalentContractSequence` (release build, `-ast-merge` of a TU
with itself).

## Cause

`ASTNodeImporter::VisitFunctionDecl` (`clang/lib/AST/ASTImporter.cpp`) reads
`auto Contracts = D->getContracts();` and passes that source-context pointer
unchanged to every `GetImportedOrCreateDecl` for the destination decl.  There
is no importer for ContractSpecifierDecl, ContractStmt or ResultNameDecl, and
no ASTStructuralEquivalence case for them, so the destination function points
at Decls, Exprs and SourceLocations owned by the source ASTContext.  The
in-tree ASTImporter unit tests keep the source TU alive, which hides the
dangling use.

## Watch test

`clang/test/Contracts/OpenBugs/astimporter-contracts-unimported.cpp` (XFAIL:
the `-emit-obj` merge asserts, the redeclaration merge gets the bogus
diagnostic).  No GCC mirror.
