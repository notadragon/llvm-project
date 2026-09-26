# CLANG-565: The P3100 null-dereference check misses member access, subscripts, virtual calls and (at -O2) member calls

**Kind:** defect (missed check)
**Status:** Open -- found 2026-09-25 (review round #12, fan-out g-e-11)
**Affects:** `-fcontracts-p3100` with `ub:expr.unary.dereference.nullptr` at
any checking semantic; `p->m`, `p->arr[i]`, `&p->m`, `p[i]`, `p->virt()`,
and at -O2 `p->f()`; at -O0 also `p->*pm`
**Workaround:** none for the missed spellings; `-fno-delete-null-pointer-checks`
restores the -O2 member-call case
**GCC:** catches every spelling here except `->*` (GCC-569 in that fork, which
misses it at every level)

## Symptom

[`p3100-null-shapes.cpp`](p3100-null-shapes.cpp) (group at
`noexcept_enforce`; each shape in a forked child) on Clang:

```
-O0: member, arrmem, vcall, subscript, ptm -> signal 11 (no check)
     arrow_addr                            -> no check, returned
-O2: member, arrmem, vcall, subscript, mcall_reads -> signal 11 (no check)
     arrow_addr, mcall                              -> no check, returned
```

GCC catches all fourteen shapes at both levels except `ptm`.  Unary `*`,
reference binding, `static_cast` to a derived reference, stores, lambdas and
aggregate copies are caught by both.  `p->b` is `(*p).b` ([expr.ref]),
`p[i]` is `*(p + i)` and `p->*pm` is `(*p).*pm` ([expr.mptr.oper]), so all of
these are null dereferences.

## Cause

`clang/lib/CodeGen/CGExpr.cpp`: the P3100 guard
(`EmitImplicitNullDerefGuard`) is emitted from `EmitTypeCheck` only when
`isP3100AccessTypeCheck` accepts the check kind -- load, store, reference
binding, member call, constructor call.  So:

- `EmitMemberExpr` / the `->` base check uses `TCK_MemberAccess`, which is not
  accepted: `np->b`, `np->arr[i]` and `&np->b` are unguarded; the later load
  is checked on the member's address, which is not null.
- a pointer subscript checks only the element address `p + i`.
- a virtual call loads the vptr through the null pointer before any guard.
- for a non-virtual member call the guard sits in the callee, on `this`, while
  the caller passes `this` as `nonnull dereferenceable`: at -O2 LLVM deletes
  the guard (it survives at -O0 and under `-fno-delete-null-pointer-checks`).
  The guard belongs at the call site, on the object expression.
- `->*` (at -O0) is unguarded for the same reason as `->`; at -O2 the check
  happens to fire.

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-member-access.cpp`,
`p3100-null-pointer-subscript.cpp`, `p3100-null-virtual-call.cpp`,
`p3100-null-member-call-optimized.cpp` and `p3100-null-ptrmem.cpp` (all
XFAIL).  GCC mirrors: `open-bug-p3100-null-shapes.C` (expected pass) and
`open-bug-p3100-null-ptrmem.C` (xfail, GCC-569).
