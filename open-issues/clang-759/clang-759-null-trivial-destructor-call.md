# CLANG-759: a trivial destructor called through a null pointer is not checked

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the check is ours; stock `-fsanitize=null` checks a
non-trivial destructor call only, as does stock GCC)
**Measured:** this branch's install of 2026-10-14 (`77a97b5653f3`; the only
commits since are tracker edits), at -O0 and -O2

## Reproducer

[`clang-759-null-trivial-destructor-call.cpp`](clang-759-null-trivial-destructor-call.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe`
(libc++ and the contracts runtime):

    struct S { int m; };
    void f(S *sp) { sp->~S(); }      // NOT reported (sp null)
    void g(S *sp) { (*sp).~S(); }    // NOT reported

## What goes wrong

`EmitCXXMemberOrOperatorMemberCallExpr` emits a call of a trivial
destructor as its object expression alone (`getLValueForThis`, "Emit LHS
for side effects"), with no type check, so `sp->~S()` and `(*sp).~S()` are
not checked under `ub:expr.unary.dereference.nullptr` or either leaf; also
`sp->S::~S()`, the destructor of a base (`dp->S::~S()`, `(*dp).S::~S()`)
and `p->~T()` in a template with `T` a trivially destructible class.  A
non-trivial destructor call is checked (as a member call, `.indirection`);
a pseudo-destructor call, `p->~I()` with `I` a scalar type, is checked
since CLANG-753 (`EmitIgnoredMemberBase`).

## Expected

One report per form under `.indirection`, like a pseudo-destructor call:
the call evaluates its object expression and accesses nothing.  For a base
at a nonzero offset, p is checked before the conversion; the destructor of
a virtual base (`vp->S::~S()`) loads the base's offset through vp, the
`.access` leaf.  GCC reports `sp->~S ()` and `(*sp).~S ()` since GCC-804's
fix (gnu_gcc `p3100-null-unaccessed-indirection-edges.h`, `sdtor` /
`sdtor_star`), and the other forms (measured on the installed GCC).

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-trivial-member-call.cpp` (XFAIL;
shared with CLANG-760).

## Found by

M66-GCC (2026-10-14), measuring the installed Clang against GCC-804's fix;
filed as a task, converted to a defect in M67-Clang.
