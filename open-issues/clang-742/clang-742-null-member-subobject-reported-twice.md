# CLANG-742: one null dereference reported twice for a member subobject at offset 0

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the check is ours)
**Measured:** this branch's install of 2026-10-13 (`c879045565b3`; the only
CodeGen change since, CLANG-739's, does not reach these paths)

## Reproducer

[`clang-742-null-member-subobject-reported-twice.cpp`](clang-742-null-member-subobject-reported-twice.cpp),
at `-std=c++26 -O0 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe`
(libc++ and the contracts runtime):

    struct I { int m; [[gnu::noinline]] int f() { return 7; } };
    struct T { I s; int n; };
    [[gnu::noinline]] int &ref_m(T *p) { return p->s.m; }
    [[gnu::noinline]] int call_s(T *p) { return p->s.f(); }
    int main() { (void)&ref_m(nullptr); call_s(nullptr); }

prints `VIOL` four times, two per call, for two null dereferences.  The
member access `p->s` checks `p` (`EmitMemberExpr`), and then the use of the
member checks the member's address again: the reference binding
(`EmitReferenceBindingToExpr`, `TCK_ReferenceBinding`) and the member call
(`EmitCXXMemberOrOperatorMemberCallExpr`, `TCK_MemberCall`).  That address
is `p` plus the member's offset, so the second check can only fire when the
first did and the offset is 0, and then it reports the same null
dereference again.  The same happens for a read of an element of a member
array, `p->arr[0]`, `(*p).arr[0]`, `(p->*pa)[0]` (the element's load checks
its address; `P3100SubscriptBaseGuarded` is set only for a subscript of a
pointer), and for `(p->*ps).f()`, `(*p).s.f()`, a reference bound to
`p->*pm` or to `(p->*pa)[0]`.

`EmitCheckedLValue` already skips that second check for a load or store of
the member itself (`p->m`, "checking it again would report the same null
dereference twice"); the three paths above lack the same rule.  Under an
enforcing semantic the first check ends the program, so only observe shows
it; at offsets other than 0 the second check never fires.

GCC reports twice too for the reference bindings, the member calls and
`(p->*pa)[0]` (once for `p->arr[0]` and `(*p).arr[0]`), measured on
gnu_gcc's install of 2026-10-13 with `-fcontracts-p4298` and
`noexcept_observe`; that is a GCC task row.

Found while measuring CLANG-740 (GCC-790 asks the same question of GCC's
`p->*pm` read).  Watch test:
`clang/test/Contracts/OpenBugs/p3100-null-member-subobject-reported-twice.cpp`.
