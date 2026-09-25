# CLANG-51: ContractStmt::getEndLoc stops before the closing paren

**Kind:** defect (wrong source range)
**Status:** Open -- found 2026-09-25 (review round #12, F1-clang10ae#e34)
**Affects:** every consumer of a contract assertion's source range:
diagnostic ranges, fix-its, tooling, `-ast-dump`
**Workaround:** none
**GCC:** no counterpart

## Symptom

[`contract-stmt-end-loc.cpp`](contract-stmt-end-loc.cpp):

```
void f(int x) pre(x > 0   ) {
  contract_assert(x > 0   );
```

dumps as `ContractStmt <col:15, col:23> pre` and
`ContractStmt <line:2:3, col:23> contract_assert`: both end at the `0`, not at
the `)` in column 27.  With a postcondition capture and no message the range
ends inside the capture list (`post [c = x] (...)` dumps as ending at `c`),
because the last sub-statement is then the capture.

## Cause

`ContractStmt::getEndLoc` (`clang/include/clang/AST/StmtCXX.h`) returns
`getSubStmts().back()->getEndLoc()`; the node stores no right-paren location.
Its assert checks `KeywordLoc`, which has nothing to do with the value
returned.

## Watch test

`clang/test/Contracts/OpenBugs/contract-stmt-end-loc.cpp` (XFAIL).  No GCC
mirror.
