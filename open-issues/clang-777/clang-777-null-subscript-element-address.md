# CLANG-777: a use of a null pointer's element that checks its address is not reported

**Status:** Open here (branch-only: the checks are a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the checks are ours)
**Measured:** this branch's install of 2026-10-15 (`4d44363fadf3`), at -O0
and -O2

## Reproducer

[`clang-777-null-subscript-element-address.cpp`](clang-777-null-subscript-element-address.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe`:

    struct S { int a; void f() {} };
    void bind(S *sp) { S &r = sp[1]; (void)r; }   // NOT reported
    void call(S *sp) { sp[1].f(); }               // NOT reported

## What goes wrong

An accessed subscript, `&sp[i].m` and `&sp[i]` check `sp` itself
(`EmitArraySubscriptExpr`, CLANG-745), but a use that emits the subscript
as a plain lvalue and then null-checks the element's address checks `sp +
i`, which is not null for a nonzero `i`: a reference bound to the element
(`S &r = sp[1]`, `sp[-1]`, an empty `ep[1]`, as an argument, returned,
`const`, captured by a lambda, of a base `B &r = dp[1]`) and a member
function called on it (`sp[1].f()`, virtually `vp[1].h()`, through a
pointer to member function `(sp[1].*pmf)()`, a non-trivial destructor
`tp[1].~T()`, a base's member function `dp[1].g()`).  None is reported at
-O0 or -O2 with a constant subscript.  With a non-constant one (`i == 1`)
they are reported at -O2 only, where the optimizer folds the check of the
inbounds `sp + i` against null into one of `sp`.  Found mirroring gnu_gcc's
`p3100-null-constant-subscript.h` (M74-GCC, the first five forms); the
other forms found measuring them (M75-Clang).

## Expected

DECISIONS.md E97 (c): for a constant subscript every null check of the
element checks `sp` itself, as gnu_gcc does since `bcbedb2c2f2`; and
Clang checks `sp` for any subscript (CLANG-745), so the non-constant case
the same, at every level.  Each is `.indirection`, reported once (a
virtual call too, as Clang reports `vp->h()`; which leaf reading the
vtable pointer is, is DECISIONS.md E102, CLANG-781).

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-constant-subscript.cpp` (XFAIL),
with gnu_gcc's forms in its order, Clang's after them, and every run
repeated with a non-constant subscript.
