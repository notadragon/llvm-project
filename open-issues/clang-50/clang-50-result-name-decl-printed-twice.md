# CLANG-50: DeclPrinter prints a result-name declaration's identifier twice

**Kind:** defect (wrong output)
**Status:** Open -- found 2026-09-25 (review round #12, F1-clang10ae#e15)
**Affects:** `Decl::print` / `Decl::dump`-style printing of a ResultNameDecl,
reachable through `-ast-print -ast-dump-filter`
**Workaround:** none
**GCC:** no counterpart

## Symptom

[`result-name-decl-printed-twice.cpp`](result-name-decl-printed-twice.cpp):

```
$ clang -cc1 -std=c++26 -fcontracts -ast-print -ast-dump-filter result result-name-decl-printed-twice.cpp
Printing result:
int resultresult
```

Plain `-ast-print` of the function is correct, because StmtPrinter prints the
result name itself.

## Cause

`DeclPrinter::VisitResultNameDecl` (`clang/lib/AST/DeclPrinter.cpp`) calls
`printDeclType(T, Name)`, which already prints the name, and then streams
`RND->getDeclName()` again.

## Watch test

`clang/test/Contracts/OpenBugs/result-name-decl-printed-twice.cpp` (XFAIL).
No GCC mirror.
