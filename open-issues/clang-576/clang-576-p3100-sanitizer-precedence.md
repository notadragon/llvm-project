# CLANG-576: Where a sanitizer check and a P3100 check are the same check, the sanitizer's semantic wins for signed overflow, bounds and bool/enum loads

**Kind:** defect
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-e-9;
ruled in DECISIONS.md I11)
**Affects:** `-fcontracts-p3100` together with `-fsanitize=signed-integer-overflow`,
`-fsanitize=array-bounds`, `-fsanitize=bool` or `-fsanitize=enum`, where the
contract configuration selects a semantic for the matching `ub:` group
**Workaround:** do not enable the sanitizer for a check whose contract
configuration matters (or give the sanitizer the same semantic with
`-fsanitize-semantic=`)
**GCC:** identical (GCC-584 in that fork)

## Ruling

DECISIONS.md I11 (2026-09-25):

> **Answer:** if both are handled at the same place, the contract
> configuration should win.  If they are diferent places then these are
> redundant checks with distinct configurations.

## Which checks share a place

Measured with the configuration at `quick_enforce` (trap) and the
sanitizer at its routed `noexcept_observe`, plus reading the code:

| Check (`ub:` group) | Where Clang handles the two | Measured with both on | Under the ruling |
|---|---|---|---|
| null dereference (`expr.unary.dereference.nullptr`) | one site: `EmitTypeCheck` (`CGExpr.cpp`) emits `EmitImplicitNullDerefGuard` in place of the sanitizer's null edge | contract | correct |
| alignment (`basic.align.object.alignment`) | one site: `EmitTypeCheck` | contract | correct |
| signed overflow `+ - *` (`expr.expr.eval.signed.integer`) | one site: `EmitAdd` / `EmitSub` / `EmitMul` (`CGExprScalar.cpp`) call `EmitImplicitSignedOverflowOp` only `if (... && !CGF.SanOpts.has(SanitizerKind::SignedIntegerOverflow))` | sanitizer | defect |
| array bounds (`expr.add.out.of.bounds.known`) | one site: `EmitArraySubscriptExpr` (`CGExpr.cpp`): `if (SanOpts.has(SanitizerKind::ArrayBounds)) EmitBoundsCheck(...) else if (ContractsP3100) ... EmitImplicitArrayBoundsGuard` | sanitizer | defect |
| bool / enum load (`conv.lval.valid.representation.bool.enum`) | one site: `EmitImplicitInvalidValueGuard` (`CGContracts.cpp`) returns the load unguarded when `SanitizerKind::Bool` / `Enum` is on | sanitizer | defect |
| division by zero, `INT_MIN / -1`, shift, float -> int | two checks: the sanitizer check (`EmitBinOpCheck`, `EmitFloatConversionCheck`) and then, separately, the P3100 guard (`EmitImplicitIntOpGuard`, the `conv.fpint` guard) | both fire (sanitizer handler, then the contract trap) | independent, correct |

## Symptom

[`p3100-sanitizer-precedence.cpp`](p3100-sanitizer-precedence.cpp) +
[`p3100-sanitizer-precedence.json`](p3100-sanitizer-precedence.json): the
configuration selects `noexcept_enforce` (semantic 7) for each group, the
sanitizers are routed at `noexcept_observe` (6), and the handler reports
which semantic it was called with:

```
./a.out ovf      handler: sem=6 comment='signed-integer-overflow' -> sanitizer wins
./a.out null     handler: sem=7 comment='null pointer dereference' -> contract wins
./a.out bounds   handler: sem=6 comment='bounds' -> sanitizer wins
./a.out bool     handler: sem=6 comment='bool' -> sanitizer wins
./a.out enum     handler: sem=6 comment='enum' -> sanitizer wins
```

## Cause

The three shared sites marked "defect" in the table test the sanitizer
option first and use the contract lowering only when it is off; the null /
alignment site in `EmitTypeCheck` does the opposite.

Fix direction: at each shared site, resolve the P3100 semantic first and,
when a contract applies (anything but assume), use the contract lowering;
fall back to the sanitizer check only when no contract applies, as the null
site does.  Update the "Sanitizer takes precedence when on" notes in
`p3100-check-table.md` to match.

## Watch test

`clang/test/Contracts/OpenBugs/p3100-precedence-overflow.cpp`, `-bounds.cpp`,
`-bool.cpp`, `-enum.cpp` (each XFAIL), and the expected pass
`p3100-precedence-null.cpp`, all with `p3100-precedence.json`; mirrored in
the GCC fork by `g++.dg/ubsan/open-bug-p3100-precedence-{overflow,bounds,bool,enum}.C`
(xfail, GCC-584) and the expected pass `open-bug-p3100-precedence-null.C`.
