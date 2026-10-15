# CLANG-766: a class member copied through a null pointer is reported under `.indirection`, the first member twice

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the leaf split is ours)
**Measured:** this branch's install of 2026-10-15 (`a53ab5a1ea22`), at -O0
and -O2

## Reproducer

[`clang-766-null-class-member-copy.cpp`](clang-766-null-class-member-copy.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe`
(libc++ and the contracts runtime):

    struct S { int m; };
    struct H { int x; S s; };
    struct H0 { S s; int x; };
    void f(H *hp) { sbyval(hp->s); }        // .indirection, not .access
    void g(H0 *hp) { S s2 = hp->s; }        // reported twice

## What goes wrong

The trivial copy of `hp->s` reads it: the copy constructor's or assignment
operator's source is emitted with `EmitCheckedLValue(..., TCK_Load)`.  But
the source is `hp->s` under a qualification conversion (`const S`, the
parameter's type), and `EmitCheckedLValue` recognises a member access only
when the glvalue *is* the `MemberExpr` (through parentheses).  So:

* the member access is not told that a load follows (`P3100MemberAccessed`),
  and checks `hp` under `.indirection`; and
* the member's own address is type-checked as a load afterwards (the
  "object expression already checked" skip also misses the cast), which
  reports `.access` again when the member is at offset 0.

Every copy of a class member is affected -- a by-value argument, copy
initialization, assignment from, a return, direct initialization in
parentheses, `(*hp).s`, `std::move(hp->s)` (a builtin call, also hiding the
member access).  A store to the member, `hp->s = s`, is right (`.access`,
once).  A scalar member read (`hp->x`) and a reference cast
(`static_cast<int &>(hp->x)`) are right.

## Expected

One report per form, under `.access`, as GCC does (measured on the
installed GCC, gnu_gcc `3c52527c364`): the copy reads the member.

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-binding-read.cpp` (XFAIL; with
CLANG-767).

## Found by

M69-Clang (2026-10-15), mirroring gnu_gcc's `p3100-null-binding-read*.C`
(CLANG-765; GCC reported the member passed by value under `.access`).
