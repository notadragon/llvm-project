# CLANG-797: `-fsanitize=vptr` faults on an object at offset zero from a null pointer

**Status:** Open here (ours: `-fcontracts-p3100` only)
**Kind:** defect
**Upstream:** `--` (stock Clang's `-fsanitize=vptr` does not fault)
**Measured:** this branch's install of `babedfbfeb89`, gnu_gcc's install of
the M86-GCC tree (`715ebf596ed`), at -O0 and -O2, every leaf
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-null-vptr-offset-zero.cpp`

## Symptom

With `-fsanitize=vptr` routed to the contract-violation handler and
`-fcontracts-p3100`, the vptr check of a member call or member access on
an object at offset zero from a null pointer reads the vtable pointer
through the null pointer and faults:

```c++
struct P { int p; };
struct W2 { virtual void w2() {} void nw() {} int r; };
struct MW : P, W2 { int z; };   // W2 is the primary base, at offset 0
struct V { virtual void h() {} void nv() {} int v; };
struct H0 { V m; int x; };
void mwq(MW *mp) { mp->W2::w2(); }               // faults
void mwnw(MW *mp) { mp->nw(); }                  // faults
int *mwaddr(MW *mp) { return &mp->r; }           // faults
void mwdpmf(MW *mp, void (W2::*p)()) { ((*mp).*p)(); }  // faults
void h0nv(H0 *hp) { hp->m.nv(); }                // faults
int *h0addr(H0 *hp) { return &hp->m.v; }         // faults
```

It faults after the P3100 report where the form's leaf is configured, and
with no report where it is ignored (`-fcontract-group-evaluation-semantic=
ub:expr.unary.dereference.nullptr:ignore`).  The same program built with
`-fsanitize=vptr` alone (no `-fcontracts-p3100`) does not fault, nor does
it without `-fsanitize=vptr`; neither does gnu_gcc.  `(mp->*p)()` keeps
its guard: the control.

## Cause

The P3100 check of the object pointer is made elsewhere -- by the
conversion to the base (`P3100BaseConversionUse`, `BaseUse.Checked`) or by
the member access whose subobject the object is
(`isP3100CheckedMemberSubobject`, `P3100BaseChecked`) -- and the type check
of the call or access is passed `SkippedChecks` with `Null` set so as not
to check it again.  `EmitTypeCheck` takes a skipped null check to mean the
pointer is non-null (`IsGuaranteedNonNull`), and the vptr check then makes
no null test before loading the vtable pointer.  The P3100 check does not
make the pointer non-null: it may report and continue, or be ignored.

## Fix direction

In `EmitTypeCheck`, under `-fcontracts-p3100`, keep the vptr check's null
guard when the null check was skipped, but for `this` and an alloca (the
cases where the skip is a real guarantee).
