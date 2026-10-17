# CLANG-796: a downcast of `*p` to a reference reported twice with `-fsanitize=null` routed

**Status:** Open here (branch-only: the double report needs the P3100
check, or the routing); the expected behaviour is DECISIONS.md E112 (open)
**Kind:** defect
**Upstream:** `--` (the P3100 checks are ours; stock `-fsanitize=null`
alone reports these twice too, two sanitizer checks of the same pointer)
**Measured:** this branch's install of `babedfbfeb89`, gnu_gcc's install of
the M86-GCC tree (`715ebf596ed`), at -O0 and -O2, every leaf
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-null-downcast-ref-sanitize-null.cpp`

## Symptom

With `-fsanitize=null` routed to the contract-violation handler (as
`-fcontracts-p3100` implies) and `ub:expr.unary.dereference.nullptr`
configured, a downcast of `*p` to a reference, `p` null, is reported
twice:

```c++
struct V { virtual void h() {} int v; };
struct D : V { int d; void dn() {} };
D &dref(V *vp) { return static_cast<D &>(*vp); }     // 2
int drdc(V *vp) { return static_cast<D &>(*vp).d; }  // 2
void dcall(V *vp) { static_cast<D &>(*vp).dn(); }    // 2 (-O2), 3 (-O0)
```

and the same for a class that is not polymorphic
(`static_cast<DS &>(*sp)`, `static_cast<DS &>(*sp).t`).  One report is the
P3100 check of the use -- the reference binding (`.indirection`), the
member access (`.access` when read) or the member call -- which replaces
the sanitizer's check of that use; the other is the sanitizer's null check
of the downcast itself (`EmitTypeCheck(TCK_DowncastReference, ...)` in
`CodeGenFunction::EmitCastLValue`, `CK_BaseToDerived`), which nothing
replaces.  At -O0
`dcall` is reported a third time by the callee's prologue check of `this`
(CLANG-792).  With the use's P3100 leaf ignored, both sanitizer checks are
made: twice, as stock `-fsanitize=null` alone ("downcast of null pointer"
and "reference binding to" / "member access within null pointer").  A
downcast of a pointer, `static_cast<D *>(vp)->d`, is reported once (a null
pointer may be downcast).  Without `-fsanitize=null` each form is reported
once.

gnu_gcc reports the reads (`drdc`, the non-polymorphic read) twice and the
other forms once (GCC-860).

## Expected

DECISIONS.md E112 (open): does E111 (a)'s rule -- with routed
`-fsanitize=null` too, a null dereference is reported once, the P3100
check replacing the sanitizer's, which is kept where the P3100 leaf is
`assume` or `ignore` -- cover forms other than a call through a pointer to
member function?  (a) yes: once where the leaf is configured.  (b) only
pmf calls: twice stays.

## Fix direction

For (a): where the downcast's operand is the glvalue `*p` and the use's
P3100 check of the same pointer is made, the downcast's sanitizer null
check moves with it (as `P3100MoveSanitizerNull` does for a pmf call):
made only where the use's leaf resolves to `assume`/`ignore`, and then
once (the use's sanitizer check skipped).
