# CLANG-788: a virtual pointer-to-member call on a member subobject is `.indirection`

**Status:** Open here (branch-only: the checks are a P3850 extension); the
expected behaviour is DECISIONS.md E102 (a)
**Kind:** defect
**Upstream:** `--` (the checks are ours)
**Measured:** this branch's build of M81-Clang (CLANG-781 fixed) and its
install of `ac166f66cf43`, gnu_gcc's install of `b75e20f45f6`, at -O0 and
-O2
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-null-virtual-pmf-member.cpp`

## Symptom

With `struct V { virtual void h(); void nv(); }`, `struct H { int x; V m;
V arr[2]; }`, `hp` null and `p` a `void (V::*)()`, a call through `p` on
a member subobject of `*hp` -- `(hp->m.*p)()`, `(hp->arr[1].*p)()`,
`((hp->*pm).*p)()`, `((*hp).m.*p)()` -- is reported once under
`ub:expr.unary.dereference.nullptr.indirection`, whether `p` designates
the virtual `h` or the non-virtual `nv`.  For the virtual function the
call reads the vtable pointer of the subobject through `hp`.

The object pointer's null check is the member access's (`hp->m`), made
while the object expression is emitted, before `p` is evaluated, and the
member call skips its own check (a member subobject is checked once,
`isP3100CheckedMemberSubobject`).  CLANG-781's fix chooses the leaf from
`p`'s virtual bit only for the call's own check (`(vp->*p)()`,
`(vp[1].*p)()`, `((vp + 1)->*p)()`), made after `p` is evaluated.

gnu_gcc reports the same forms the same way (all `.indirection`).

## Expected

DECISIONS.md E102 (a): `.access` for every operation that reads the vtable
pointer through the null pointer -- the virtual forms `.access`, the
non-virtual ones `.indirection`, each once.

## Fix direction

Defer the member access's null check of the object pointer (`hp`) to the
call, after `p` is evaluated, and emit it there with the leaf `p`'s
virtual bit selects, as `EmitCXXMemberPointerCallExpr` does for the
call's own check.  The member access emits its check from
`EmitMemberExpr` (arrow), `EmitPointerToDataMemberBinaryExpr` (arrow) or
`EmitCheckedLValue` (`(*hp).m`), so the deferral must name the one
access whose check it takes over.
