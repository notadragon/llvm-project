# CLANG-794: with `-fsanitize=vptr`, a pmf call on a member subobject faults before its null check

**Status:** Open here (branch-only: the deferred check is a P3850
extension)
**Kind:** defect
**Upstream:** `--` (the checks are ours)
**Measured:** this branch's install of the M85-Clang tree (before the fix),
gnu_gcc's install of the `333467f4592` tree, at -O0 and -O2
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-null-pmf-member-vptr.cpp`

## Symptom

With `-fsanitize=vptr` (routed to the contract-violation handler) and
`ub:expr.unary.dereference.nullptr` configured, a call through a pointer
to member function of a polymorphic class on a member subobject of the
object a null pointer points to -- `(hp->m.*p)()`, `(hp->arr[1].*p)()`,
`((hp->*pm).*p)()`, `((*hp).m.*p)()`, `(dp->m.*p)()` on a base at a
nonzero offset, `(hp[1].m.*p)()`, virtual `p` or not -- is not reported:
the program faults first.  `(vp->*p)()`, the control, is reported once.
gnu_gcc reports each form once.

Pre-existing since CLANG-788 (M83-Clang), which defers the member
access's P3100 null check of `hp` until the pointer to member function is
evaluated (`P3100DeferNull`).  The call's own type check of the subobject
skips its null check (the member access covers it), so its vptr check
loads the vtable pointer through `&hp->m` without testing it, before the
deferred P3100 check is made.

## Expected

Once, as gnu_gcc and as without `-fsanitize=vptr` (DECISIONS.md E102 (a)):
the null dereference is reported before the vptr check reads through it.

## Fix direction

In `EmitCXXMemberPointerCallExpr`, when the member access's null check was
deferred, skip the vptr check in the call's type check and make it after
the deferred P3100 check (a type check with only `Vptr` not skipped).
