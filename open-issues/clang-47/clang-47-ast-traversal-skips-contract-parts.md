# CLANG-47: RecursiveASTVisitor and ASTNodeTraverser visit only the result name and condition of a ContractStmt

**Kind:** defect (incomplete AST traversal and dump)
**Status:** Open -- found 2026-09-25 (review round #12, F1-clang10ae#e4)
**Affects:** `-ast-dump`, and every RecursiveASTVisitor client (AST matchers,
`-ast-list`, indexing, refactoring, clang-tidy) on a contract with a message,
label, postcondition capture or requires-clause
**Workaround:** none
**GCC:** no counterpart

## Symptom

[`ast-traversal-skips-contract-parts.cpp`](ast-traversal-skips-contract-parts.cpp),
`int f(int x) post [c = x] (r : r == c, "msg")`:

- `-ast-dump` shows the ContractStmt with only the ResultNameDecl and the
  condition; the capture `c` (and its initializer) and the `"msg"`
  StringLiteral are absent.
- `-ast-list` (a RecursiveASTVisitor) prints `f x r y`: the capture `c` is
  missing, while the lambda init-capture `y` in the body is listed.

## Cause

`DEF_TRAVERSE_STMT(ContractStmt, ...)` in
`clang/include/clang/AST/RecursiveASTVisitor.h` traverses the result name and
`getCond()` and then sets `ShouldVisitChildren = false`;
`ASTNodeTraverser::VisitContractStmt` (`ASTNodeTraverser.h`) likewise visits
only those two, and ContractStmt is in the traverser's custom-children list.
The message, label, captures and requires-clause are sub-statements that
neither walks.  Overlaps the open cor3ntin design item CR-09 (make them
children).

## Watch test

`clang/test/Contracts/OpenBugs/ast-traversal-skips-contract-parts.cpp`
(XFAIL: `-ast-dump` and `-ast-list` FileCheck runs).  No GCC mirror.
