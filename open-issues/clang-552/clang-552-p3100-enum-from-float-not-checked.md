# CLANG-552: Float -> non-fixed enum cast: range UB not checked

**Kind:** defect (missed check)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-c-10)
**Affects:** `-fcontracts-p3100`; `static_cast<E>(f)` with `f` floating
point and `E` an enumeration without a fixed underlying type, whose value is
outside the enumeration's range
**Workaround:** cast through an integer type first
(`static_cast<E>(int(f))`), which takes the enum-range check
**GCC:** checks it, but through the fpint group and message against the
enum's narrowed precision (GCC-549 in that fork)

## Symptom

[`enum-from-float.cpp`](enum-from-float.cpp) with
[`enum-from-float.json`](enum-from-float.json) (enum group observed,
`ub:conv.fpint` ignored):

```
enum-from-float.cpp:19: implicit(enumeration value out of range) failed
0 7
```

Only the integer cast (A) is reported; the value 7 escapes from B.  With
`ub:conv.fpint` observed there is still no report at the cast (7.0 fits the
LLVM integer type).  [expr.static.cast]: the floating value is converted to
the underlying type "and subsequently to the enumeration type", so the
second step is `ub:expr.static.cast.enum.outside.range`.

## Cause

`ScalarExprEmitter::EmitScalarConversion`
(`clang/lib/CodeGen/CGExprScalar.cpp`) emits the P3100 enum-range guard
(`EmitEnumCastInRangePredicate`) only when the source LLVM type is an
integer (`isa<llvm::IntegerType>(SrcTy)`).  Fix direction: for a floating
source, apply the fpint guard against the underlying type and then the
enum-range guard to the converted integer.

## Watch test

`clang/test/Contracts/OpenBugs/p3100-enum-from-float.cpp` with
`p3100-enum-from-float.json` (XFAIL); mirrored in the GCC fork
(`g++.dg/contracts/cpp26/open-bug-p3100-enum-from-float.C`, xfail run).
