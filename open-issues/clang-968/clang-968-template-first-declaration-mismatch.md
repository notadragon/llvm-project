# CLANG-968: first declarations of a function template in two partitions are not compared

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-03, the install (`contracts-p3850-working`
`3c2641bbeaa3`)
**Watch test:** `clang/test/Contracts/OpenBugs/module-partitions-template-first-declaration-mismatch.cpp`
**Found by:** M6b (porting EricWF's `Modules/contracts-mismatch-partitions.cppm`)
**Band:** `1062-p2900-base-serialization` (`Sema::CheckMergedFunctionContracts`)

## Symptom

```
export module p:a;
export template <class T> T tmpl(T x) pre(x > T{});

export module p:b;
export template <class T> T tmpl(T x) pre(x >= T{});
```

An importer of `p` (which re-exports both) that calls `tmpl(1)` gets no
diagnostic.  The same shape with non-template functions is diagnosed
("function redeclaration differs in contract specifier sequence",
`module-partitions-first-declaration-mismatch.cpp`).

## Expected

The mismatch diagnosed where both declarations are visible, as for a
function: [dcl.contract.func] requires no diagnostic for first declarations
in different translation units, but the implementation rejects wherever it
sees both declarations (DECISIONS.md E233's rule), and should do so for
templates too.
