# CLANG-768: an empty base or member copied through a null pointer is reported under `.access`

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the leaf split is ours)
**Measured:** this branch's install of 2026-10-15 (`a53ab5a1ea22`), at -O0
and -O2

## Reproducer

[`clang-768-null-empty-base-copy.cpp`](clang-768-null-empty-base-copy.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.indirection:observe`:

    struct E {};
    struct DE : A, E {};
    struct HE { int x; E e; };
    void f(DE *dp, E &e) { e = *dp; }     // NOT reported (.access instead)
    void g(HE *hp, E &e) { hp->e = e; }   // NOT reported (.access instead)

## What goes wrong

The trivial copy of an empty class reads and writes no object, so by
DECISIONS.md E86 (a) its null check is `.indirection` (CLANG-762's fix gave
`EmitTypeCheck` that rule for a load or store whose type is empty).  Two
paths miss it:

* an empty non-virtual base of `*dp` copied (`e = *dp`, `E e2 = *dp`, by
  value, returned, `e = std::move(*dp)`, stored to through
  `static_cast<E &>(*dp) = e` or `dp->E::operator=(e)`): `EmitCheckedLValue`
  checks `*dp` before the conversion as a load or store of a `DE`, which is
  not empty, and `EmitP3100BaseConversionCheck` the same for the call;
* a store to an empty member, `hp->e = e`: the member access is told a
  store follows and checks `hp` under `.access` (the copy from `hp->e` is
  `.indirection` only because of CLANG-766).

An empty *virtual* base is right: copying it reads the base's offset
through the pointer, `.access`.

## Expected

One report per form under `.indirection`, none under `.access`.  GCC
reports the bases under `.indirection` (gnu_gcc `990b2b6a85b`), but does not
check `e = std::move(*dp)`, the empty members, or an empty base of a member
(`e = hp->d`) at all -- owed to gnu_gcc.

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-empty-class-copy-extra.cpp`
(XFAIL; also GCC's extra forms of `p3100-null-empty-class-copy.h`).

## Found by

M69-Clang (2026-10-15), from M68-GCC's measurement (CLANG-765: `e = *dp`
under `.access`).
