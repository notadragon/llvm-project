# CLANG-780: a dynamic_cast to a reference of `*p` is not checked for null

**Status:** Open here (branch-only: the checks are a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the checks are ours)
**Measured:** this branch's install of 2026-10-15 (`4d44363fadf3`), at -O0
and -O2

## Reproducer

[`clang-780-null-dynamic-cast-reference.cpp`](clang-780-null-dynamic-cast-reference.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe`:

    void f(V *vp) { (void)dynamic_cast<W &>(*vp); }   // NOT reported

## What goes wrong

`EmitCastLValue`'s `CK_Dynamic` case emits the operand with `EmitLValue`,
which checks nothing for `*vp` or `vp[1]`, and `EmitDynamicCast`'s type
check is `TCK_DynamicOperation`, which allows a null pointer (the pointer
form `dynamic_cast<W *>(vp)` is defined for a null `vp`).  So
`dynamic_cast<W &>(*vp)`, `dynamic_cast<const W &>(*vp)` and
`dynamic_cast<W &>(vp[1])` with `vp` null are not reported; the program
faults reading the vtable pointer.  One of a member, `hp->m`, is checked by
the member access.  gnu_gcc reports all of them once under `.indirection`.
Found 2026-10-16 (M75-Clang, measuring CLANG-777's forms).

## Expected

An indirection through the null pointer, reported once under
`.indirection`, as a member function called on `*vp` is (whether reading
the vtable pointer makes both `.access` is DECISIONS.md E102); a reference
parameter is not checked again (E92 (a)).

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-dynamic-cast-reference.cpp`
(XFAIL).
