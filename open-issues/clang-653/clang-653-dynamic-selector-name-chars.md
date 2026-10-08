# CLANG-653: a P3595 dynamic selector name that is not identifiers is accepted

**Status:** Open.
**Kind:** defect.
**Affects:** measured 2026-10-07 on the branch install at `97f9f8f51b4e`.
The counterpart of GCC-671; found writing the CLANG-651 mirror of GCC's
`p3595-dynamic-bad-name-chars.C`.
**Watch test:** none separate; `clang/test/Contracts/p3595-dynamic-bad-name-chars.cpp`
lands with the fix.

## What is wrong

A dynamic selector's name is emitted as a symbol (C linkage) or mangled
into one (C++ linkage), but the configuration parser rejected only empty
components of a C++ name.  Measured with `nm`: `ns::sel<int>` gives
`_ZN2ns8sel<int>Ev`, `ns::operator()` gives `_ZN2ns10operator()Ev`,
`sel(int)` gives `_Z8sel(int)v`, `a b` gives `_Z3a bv`, and `ns::1sel`
gives `_ZN2ns41selEv`, an ambiguous mangling.  For C linkage, `1sel`,
`sel<int>`, `ns::sel` and an empty name are emitted as given.

## Cause

`ContractOptions.cpp`'s `"dynamic"` parsing checks a C++ name for empty
components only, and a C name not at all.

## Fix

As GCC-671: each component of a C++ name, and the whole of a C name, must
be an identifier (a letter, `_`, `$` or a UTF-8 byte, then those or
digits); a C name gets its own "is not a valid identifier" error.
