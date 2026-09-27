# CLANG-524: `-fcontracts` on a C input is accepted silently and links `-lcontracts`

**Kind:** defect (low)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-13)
**Affects:** `clang -fcontracts` on a C input
**Workaround:** do not pass `-fcontracts` for C
**GCC:** warns "command-line option '-fcontracts' is valid for C++/ObjC++ but
not for C"

## Symptom

```
$ clang -### -std=c23 -fcontracts c-input-fcontracts.c
  -> cc1 gets "-fcontracts", the link gets "-lcontracts", no warning
```

## Cause

`tools::wantsCxxContracts` (`clang/lib/Driver/ToolChains/CommonArgs.cpp`)
decides from the arguments alone and ignores the input language, and the
Gnu link step (`tools::gnutools::Linker::ConstructJob`,
`clang/lib/Driver/ToolChains/Gnu.cpp`) uses the same predicate.

Fix direction: render `-fcontracts` to cc1 only for a C++ input (an
unclaimed argument then gets the usual "argument unused" warning), and base
the link decision on whether any input is C++ -- which the link step cannot
see from object files, so the decision has to be made where the inputs'
types are known.

## Watch test

`clang/test/Contracts/OpenBugs/c-fcontracts-no-warning.c` (`-###` +
FileCheck; XFAIL), mirrored in the GCC fork by the expected pass
`gcc.dg/contracts/open-bug-c-fcontracts-warning.c`.
