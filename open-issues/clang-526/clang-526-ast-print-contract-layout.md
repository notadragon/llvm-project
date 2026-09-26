# CLANG-526: -ast-print puts contract specifiers before override/final, and prints contract_assert without indent or newline

**Kind:** defect (low; -ast-print round trip)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-18)
**Affects:** `-ast-print` (and every `Decl::print` / `Stmt::printPretty`
user) of a member function with both virt-specifiers and contracts, and of any
`contract_assert`
**Workaround:** none
**GCC:** n/a (no -ast-print counterpart)

## Symptom

[`ast-print-contract-before-virt-specifier.cpp`](ast-print-contract-before-virt-specifier.cpp),
`-fcontracts-p3097 -ast-print`:

```
source:   int f (int x) const override final pre (x > 0);
printed:  int f(int x) const pre(x > 0) override final;
reparse:  error: 'final' must appear before the function contract specifiers

source:   int g (int x) override pre (x > 0) { contract_assert (x != 0); return x; }
printed:      int g(int x) pre(x > 0) override {
          contract_assert(x != 0);        return x;
              }
          (contract_assert at column 0, `return x;' on the same line)
```

## Cause

- `DeclPrinter::VisitFunctionDecl` (`clang/lib/AST/DeclPrinter.cpp`) prints
  the contract specifiers right after the trailing requires-clause, before
  the virt-specifiers (`override`/`final`, printed from the attributes later).
- `StmtPrinter::VisitContractStmt` (`clang/lib/AST/StmtPrinter.cpp`) has no
  `Indent()` and no trailing `NL` for a `contract_assert`, unlike
  `VisitReturnStmt`.

Fix direction: print the contracts after the virt-specifiers; add
`Indent()` / `NL` for the assert form.  CLANG-50 is another DeclPrinter
contract bug.

## Watch test

`clang/test/Contracts/OpenBugs/ast-print-contract-after-virt-specifier.cpp`
(FileCheck plus a reparse of the output) and
`ast-print-contract-assert-layout.cpp` (FileCheck `--strict-whitespace`),
both XFAIL.  No GCC mirror.
