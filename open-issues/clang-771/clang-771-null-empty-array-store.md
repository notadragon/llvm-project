# CLANG-771: a store to an empty element through a null pointer is reported under `.access`

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the leaf split is ours)
**Measured:** this branch's install of 2026-10-15 (`b201991a1aa8`), at -O0
and -O2

## Reproducer

[`clang-771-null-empty-array-store.cpp`](clang-771-null-empty-array-store.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.indirection:observe`:

    struct E {};
    struct HA { int x; E ea[2]; };
    void f(HA *hp, E &e) { hp->ea[1] = e; }   // NOT reported (.access instead)
    void g(E *ep, E &e) { ep[1] = e; }        // NOT reported (.access instead)

## What goes wrong

The trivial copy of an empty class writes no object, so by DECISIONS.md
E86 (a) its null check is `.indirection`; CLANG-768's fix gave a store to
an empty member, `hp->e = e`, that leaf.  A store to an element goes
through `EmitCheckedLValue`'s subscript branch instead, which emits the
subscript as accessed: `EmitArraySubscriptExpr` checks the subscripted
pointer (`ep`, or `hp` through the member access of a member array) as an
accessed subscript, `.access`, whatever the element's type.  The same holds
for `(*hp).ea[1] = e`, a two-dimensional member array, a move,
`hp->ea[1].operator=(e)` and the first element at the object's address;
`ep[0] = e` is reported under both leaves (the element's own address is
checked too when only `.indirection` is configured).

## Expected

One report per form under `.indirection`, none under `.access`.  GCC
reports `hp->ea[1] = e` under `.indirection` (`earray_store` in gnu_gcc's
`p3100-null-empty-class-copy-extra*.C`); it checks the element's address
for `ep[i]`, so `ep[1] = e` is not reported there (the CLANG-745
divergence).

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-empty-array-store.cpp` (XFAIL).
