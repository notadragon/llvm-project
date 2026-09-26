# CLANG-524: clang-cl /std:c++latest does not enable contracts; the -std check is a hand-written spelling list

**Kind:** defect (low) + cleanup
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-13)
**Affects:** `clang-cl /std:c++latest` (C++26 contracts off by default); and
`clang -fcontracts` on a C input (accepted silently, links `-lcontracts`)
**Workaround:** `clang-cl /std:c++latest -fcontracts`; do not pass
`-fcontracts` for C
**GCC:** no cl driver; for C input GCC warns "command-line option
'-fcontracts' is valid for C++/ObjC++ but not for C"

## Symptom

[`drv-clang-cl-std-latest.cpp`](drv-clang-cl-std-latest.cpp):

```
$ clang-cl /std:c++latest /Zs drv-clang-cl-std-latest.cpp
drv-clang-cl-std-latest.cpp(6,15): error: expected function body after function declarator
$ clang-cl -### /std:c++latest ...      -> cc1 gets "-std=c++2d", no "-fcontracts"
$ clang++ -std=c++2d -fsyntax-only ...  -> OK
$ clang -### -std=c23 -fcontracts x.c   -> cc1 gets "-fcontracts", link gets "-lcontracts", no warning
```

## Cause

`tools::wantsCxxContracts` (`clang/lib/Driver/ToolChains/CommonArgs.cpp`)
compares `Args.getLastArgValue(OPT_std_EQ)` against literal spellings
(`c++26`, `c++2c`, `c++2d`, ..., including `c++latest`, which is not a
clang `-std=` value), never sees `/std:` (`OPT__SLASH_std`), and ignores the
input language.  Every new standard spelling has to be added by hand.

Fix direction: decide the C++26 default in cc1 from the `LangStandard`
(`isCPlusPlus26()`), keeping the driver predicate only for the link decision;
warn on `-fcontracts` for a C input.  CLANG-54 is in the same function.

## Watch test

`clang/test/Contracts/OpenBugs/clang-cl-std-latest.cpp` (clang-cl verify;
XFAIL; no GCC mirror) and `c-fcontracts-no-warning.c` (`-###` + FileCheck;
XFAIL), the latter mirrored in the GCC fork by the expected pass
`gcc.dg/contracts/open-bug-c-fcontracts-warning.c`.
