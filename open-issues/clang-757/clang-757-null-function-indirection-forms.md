# CLANG-757: a call or reference binding through a conditional, comma or `reinterpret_cast` yielding `*fp` is not checked

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the check is ours)
**Measured:** this branch's install of 2026-10-14 (`0bfa0e05cb4e`; the only
commits since are tracker edits), at -O0

## Reproducer

[`clang-757-null-function-indirection-forms.cpp`](clang-757-null-function-indirection-forms.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe`
(libc++ and the contracts runtime):

    F &r = b ? *fp : *gp;               // NOT reported (fp or gp null)
    F &r = ((void)0, *fp);              // NOT reported
    F &r = reinterpret_cast<F &>(*gp);  // NOT reported (G *gp null)

## What goes wrong

`EmitImplicitFunctionIndirectionGuard` (CLANG-755) checks a call through,
or a reference bound to, a glvalue of function type that is `*fp` through
parentheses and `CK_NoOp` casts.  A conditional or comma expression
yielding `*fp` (`(b ? *fp : *gp)()`, `((void)0, *fp)()`, and the same
bound to `F &`) is an indirection through the pointer chosen, and
`reinterpret_cast<F &>(*gp)` (a `CK_LValueBitCast`) one through `gp`; none
is checked, so the call faults.  For objects, a reference bound to
`b ? *p : *q` is reported (its type check sees the address chosen).

## Expected

One report per form under `.indirection`, as for `*fp` itself; nothing
when the operand chosen is a function named directly
(`(b ? fn : *fp)()` with `b` true).  GCC reports every form (GCC-800, its
`p3100_function_call_indirection_p`).

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-function-indirection-forms.cpp`
(XFAIL).

## Found by

M64-GCC (2026-10-14), measuring the installed Clang against GCC-800's fix;
filed as a task, converted to a defect in M65-Clang.
