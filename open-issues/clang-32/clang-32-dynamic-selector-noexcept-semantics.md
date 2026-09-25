# CLANG-32: A P3595 dynamic selector returning `noexcept_observe` or `noexcept_enforce` becomes an enforced violation

**Kind:** defect (wrong semantic)
**Status:** Open -- found 2026-09-25 (review round #12, B-misc#55,
F1-clang10ae#c52); recorded in `p3850impl/TODO.md` (in `notadragon_wg21`)
as a "known gap" with no user deferral
**Affects:** `-fcontracts-p4298` with P3595 dynamic selection
(`output.dynamic` in the contract configuration file)
**Workaround:** none; a selector can only choose among the four C++26
semantics
**GCC:** same defect

## Symptom

[`dynamic-noexcept-selector.cpp`](dynamic-noexcept-selector.cpp) with
[`dynamic-noexcept-selector.json`](dynamic-noexcept-selector.json), selector
returning `noexcept_observe` (6), `-fcontracts-p4298`:

```
sem=3
Aborted (core dumped)
```

The handler sees `enforce` (3) and the program terminates, where it should see
`noexcept_observe` and continue.  Returning `noexcept_enforce` (7) also reports
`sem=3`.  Returning `observe` gives `sem=2` and exit 0.  Without
`-fcontracts-p4298` the enforced violation is the intended behaviour for an
invalid value.

## Cause

The transform table covers raw values 1..4 only:

* `precomputeDynamicTable` (`clang/lib/Sema/SemaContract.cpp`) fills
  `for (unsigned R = 1; R <= 4; ++R)`;
* `ContractStmt::getDynTransform` (`clang/include/clang/AST/StmtCXX.h`) maps
  any raw value outside 1..4 to the sentinel, and the table (`DynTable_`) has
  four entries;
* `CodeGenFunction::EmitContractStmtAsFullStmt`
  (`clang/lib/CodeGen/CGContracts.cpp`) adds switch cases for 1..4 only, so 6
  and 7 hit the default, the enforced-violation block.

All three need the two `noexcept_*` values when `-fcontracts-p4298` is in
effect.

## Watch test

`clang/test/Contracts/OpenBugs/dynamic-noexcept-selector.cpp` (with `.json`,
XFAIL), mirrored in the GCC fork.
