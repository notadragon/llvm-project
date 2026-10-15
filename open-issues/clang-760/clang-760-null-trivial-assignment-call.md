# CLANG-760: a trivial assignment operator called through a null pointer is not checked

**Status:** Open here (branch-only: the check is a P3850 extension; stock
`-fsanitize=null` has the same gap, CLANG-763 in `../../bug-reports/`)
**Kind:** defect
**Upstream:** `--` (the check is ours)
**Measured:** this branch's install of 2026-10-14 (`77a97b5653f3`), at -O0
and -O2

## Reproducer

[`clang-760-null-trivial-assignment-call.cpp`](clang-760-null-trivial-assignment-call.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe`
(libc++ and the contracts runtime):

    struct S { int m; };
    void f(S *sp, S &s) { sp->operator=(s); }   // NOT reported (sp null); faults
    void g(S *sp, S &s) { (*sp).operator=(s); } // reported (.access)
    void h(S *sp, S &s) { *sp = s; }            // reported (.access)

## What goes wrong

`EmitCXXMemberOrOperatorMemberCallExpr` emits a trivial copy or move
assignment as an aggregate copy into `getLValueForThis(true)`, whose
`IsArrow` path does not honour `EmitCheckedForStore` (an upstream FIXME;
upstream's #203737 checks the left operand of `(*sp).operator=` and `*sp =`
but says "`lhs->` not handled yet").  So `sp->operator=(s)`, from a
temporary (`sp->operator=(S())`) and a base's (`dp->S::operator=(s)`), store
through a null pointer with no check under `ub:expr.unary.dereference.nullptr`
or either leaf, and fault.

## Expected

One report per form under `.access`, as for `*sp = s`: the assignment
stores through the pointer.  For a base at a nonzero offset, p is checked
before the conversion.  GCC reports each (measured on the installed GCC;
stock GCC's `-fsanitize=null` too: "store to null pointer").

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-trivial-member-call.cpp` (XFAIL;
shared with CLANG-759).

## Found by

M67-Clang (2026-10-14), measuring the trivial member calls next to
CLANG-759.
