# CLANG-806: with `-fsanitize=vptr` routed, a null downcast at a nonzero offset faults before its report

**Status:** Open here (branch-only: the P3100 check is ours; the stock
`vptr` check faults the same way without contracts)
**Kind:** defect
**Upstream:** `--` (the P3100 checks are ours)
**Measured:** this branch's install of `95f6fc8e33ee` at -O0 and -O2,
with `-fsanitize=vptr` and with `-fsanitize=null,vptr` routed and
`ub:expr.unary.dereference.nullptr` configured; stock Clang 18.1.0,
22.1.6 and trunk with `-fsanitize=vptr` and `-fsanitize=null,vptr` alone
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-null-downcast-ref-offset-vptr.cpp`

## Symptom

A downcast of `*p` to a reference, `p` null, with the base at a nonzero
offset in a polymorphic derived class, is checked for null on `p` by the
use of the downcast object (CLANG-802, fixed).  With `-fsanitize=vptr`
routed as well, every such form is reported 0 times, at -O0 and -O2:

```c++
struct V { virtual void h() {} int v; };
struct X { virtual void x() {} long pad; };
struct D2 : X, V { int d; void dn() {} virtual void dv() {} }; // V at 16
int rd(V *vp) { return static_cast<D2 &>(*vp).d; }  // 0, faults
void vc(V *vp) { static_cast<D2 &>(*vp).dv(); }     // 0, faults
```

-- the read, the binding, the non-virtual call, the address of a member,
the store, the rvalue binding and the three virtual calls of gnu_gcc's
`p3100-null-downcast-ref-offset.h` (GCC-869..872).  The forms that are not
polymorphic and those at offset zero are reported once (with
`-fsanitize=null` too, the offset-zero forms twice: CLANG-796, accepted).
gnu_gcc reports each once (GCC-872, its `vptr` check skipping the null
pointer, DECISIONS.md E116 (a)).

## Cause

`EmitCastLValue` (`CK_BaseToDerived`) type-checks the downcast
(`TCK_DowncastReference`) before the use is emitted.  The `vptr` check
there skips a null pointer, but tests the derived object's address, `p`
minus the offset, which is not null where `p` is, so it reads the vtable
pointer through it and faults -- before the use's P3100 null check, which
tests `p` (`P3100ElementBase`), can report.  The use's own `vptr` check
(a member access or call on the derived class) does the same after the
report.

This is not CLANG-793's accepted shape (DECISIONS.md E115 (a)): there the
`vptr` check of a member subobject at a nonzero offset faults after the
P3100 report, or with none where the leaf is ignored; here the leaf is
configured and nothing is reported.

Stock Clang 18.1.0 to trunk fault the same way with `-fsanitize=vptr` or
`-fsanitize=null,vptr` alone (`SEGV on unknown address
0xfffffffffffffff0`); with `-fsanitize=null` the stock null check misses
the downcast (CLANG-803, DECISIONS.md E123 open).  Only the P3100 half is
filed here.

## Fix direction

Under `-fcontracts-p3100`, where a leaf of the group is checked, mark the
downcast's entry in `P3100ElementBase` and have the `vptr` check of an
address so marked test `p` for null instead: the null case belongs to the
P3100 check (DECISIONS.md E116 (a), the rule gnu_gcc's GCC-872 applies).
With the group ignored the `vptr` check stays stock.
