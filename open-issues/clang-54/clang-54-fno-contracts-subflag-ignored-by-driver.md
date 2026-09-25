# CLANG-54: The driver ignores -fno-contracts-pNNNN

**Kind:** defect (wrong driver behaviour)
**Status:** Open -- found 2026-09-25 (review round #12, F2-clang10fj#69, #91)
**Affects:** a per-paper contracts flag cancelled by its `-fno-` form, below
C++26 (at C++26 contracts are on regardless); the C flag `-fcontracts-p4299`
likewise at link time
**Workaround:** drop the cancelled flag instead of negating it
**GCC:** the front end honours the negation (contracts stay off); its C++
driver still links `-lstdc++exp -lcontracts` (not tracked under this ID)

## Symptom

[`fno-contracts-subflag.cpp`](fno-contracts-subflag.cpp):

```
$ clang++ -std=c++23 -fcontracts-p3400 -fno-contracts-p3400 -### fno-contracts-subflag.cpp
... "-fcontracts" ...          (cc1)
... "-lcontracts" ...          (link)
$ clang++ -std=c++23 -fcontracts-p3400 -fno-contracts-p3400 -fsyntax-only fno-contracts-subflag.cpp
(accepted -- the contract compiles; with no flags at all it is a syntax error)
```

For C, `clang -std=c23 -fcontracts-p4299 -fno-contracts-p4299` correctly
passes no contracts flag to cc1 but still links `-lcontracts`.

## Cause

`tools::wantsCxxContracts` (`clang/lib/Driver/ToolChains/CommonArgs.cpp`)
decides with `Args.hasArg(OPT_fcontracts_p3097, ..., OPT_fcontracts_p4301)`,
which is true for a flag that a later `-fno-` form cancels; it needs
`hasFlag(pos, neg, false)` per sub-flag.  The Gnu link step
(`tools::gnutools::Linker::ConstructJob`, `clang/lib/Driver/ToolChains/Gnu.cpp`)
adds `-lcontracts` on `wantsCxxContracts(Args) ||
Args.hasArg(OPT_fcontracts_p4299)`, with the same flaw for the C flag.

## Watch test

`clang/test/Contracts/OpenBugs/fno-contracts-subflag-driver.cpp` (C++,
XFAIL) and `clang/test/Contracts/OpenBugs/fno-contracts-p4299-driver.c` (C,
XFAIL).  Mirror of the C++ shape:
`gcc/testsuite/g++.dg/contracts/cpp26/open-bug-fno-contracts-subflag.C`,
an expected pass (GCC's front end leaves contracts off).  No GCC mirror for
the C shape: GCC's C driver is right, and the link line is its only
observable.
