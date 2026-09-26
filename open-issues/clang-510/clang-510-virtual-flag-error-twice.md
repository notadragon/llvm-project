# CLANG-510: "contracts on virtual functions require -fcontracts-p3097" is issued twice in a class template

**Kind:** defect (duplicate diagnostic; low priority)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-19)
**Affects:** `-fcontracts` without `-fcontracts-p3097`; a contract on a member
of a class template that is virtual at its definition (here through
`override`)
**Workaround:** none needed (the program is ill-formed either way)
**GCC:** one error ("contracts cannot be added to virtual functions")

## Symptom

[`virtual-flag-error-twice.cpp`](virtual-flag-error-twice.cpp):

```
virtual-flag-error-twice.cpp:12:8: error: contracts on virtual functions require '-fcontracts-p3097'
virtual-flag-error-twice.cpp:12:8: error: contracts on virtual functions require '-fcontracts-p3097'
virtual-flag-error-twice.cpp:14:26: note: in instantiation of member function 'S<int>::f' requested here
```

## Cause

`Sema::CheckFunctionContracts` (`clang/lib/Sema/SemaContract.cpp`) issues
`err_contracts_on_virtual_require_flag` whenever `MD->isVirtual()`, and it
runs for the template pattern and again for each instantiation
(`IsInstantiation`).

Fix direction: on instantiation, skip the check when the pattern was already
non-dependently virtual (it was diagnosed there); keep it for members that
become virtual only on instantiation.

## Watch test

`clang/test/Contracts/OpenBugs/virtual-flag-error-twice.cpp` (XFAIL),
mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-virtual-flag-error-twice.C` (which pins
GCC's diagnostic but, since a `dg-error` consumes every matching message on
its line, cannot detect a duplicate).
