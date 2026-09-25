# CLANG-481: `-fcontracts-allow-assume` is ignored in C

**Kind:** defect
**Status:** Open -- found 2026-09-25 (recording decision A4 in `p3850impl/DECISIONS.md`)
**Affects:** `clang -fcontracts-p4299 -fcontracts-allow-assume` on a C file
**Workaround:** none
**GCC:** accepts the flag in C but it is equally inert (GCC-75 in that fork)

## Symptom

```
clang: warning: argument unused during compilation: '-fcontracts-allow-assume'
```

and `__clang_contracts_allow_assume` is not defined.  The user ruled
(2026-09-25) that the flag is to be honoured in C: define the macro and let C
contract queries resolve to the assume semantic.

## Cause

The driver forwards `-fcontracts-allow-assume` only for C++ compiles, and
`InitPreprocessor.cpp` defines `__clang_contracts_allow_assume` only on the
C++ path.  C query construction (`ContractOptions`) also has to admit assume
once the flag reaches cc1.

## Watch test

`clang/test/Contracts/OpenBugs/c-allow-assume-macro.c` (XFAIL), mirrored in
the GCC fork by GCC-75's test.
