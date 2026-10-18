# CLANG-802: a downcast of `*p` to a reference with the base at a nonzero offset is not checked

**Status:** Open here (branch-only: the P3100 check; stock -fsanitize=null
misses it too, CLANG-803)
**Kind:** defect
**Upstream:** `--` (the P3100 checks are ours)
**Measured:** this branch's install of `1bec9777321a`, gnu_gcc's install
of the M88-GCC tree (`7ed1969fc68`), at -O0 and -O2, every leaf, and with
`-fsanitize=null` routed
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-null-downcast-ref-offset.cpp`

## Symptom

A downcast of `*p` to a reference, `p` null, is checked by the use of the
downcast object -- a read of a member (`.access`), a reference bound to
it or a non-virtual member call on it (`.indirection`).  Where the base is
at a nonzero offset in the derived class, nothing is reported under any
leaf:

```c++
struct V { virtual void h() {} int v; };
struct X { virtual void x() {} long pad; };
struct D2 : X, V { int d; void dn() {} };          // V at offset 16
int rd(V *vp) { return static_cast<D2 &>(*vp).d; } // 0
D2 &bind(V *vp) { return static_cast<D2 &>(*vp); } // 0
void call(V *vp) { static_cast<D2 &>(*vp).dn(); }  // 0
```

and the same for a class that is not polymorphic.  At offset zero each is
reported.  gnu_gcc reports the reads once but neither the binding nor the
call, and with `-fsanitize=null` routed the reads three times and the
binding and the call twice (owed to gnu_gcc).

## Cause

`EmitCastLValue` (`CK_BaseToDerived`) forms the derived object's address,
`p` minus the base's offset, and the use's type check tests that address,
which is not null where `p` is.

## Fix direction

Map the derived object's address to the operand's in `P3100ElementBase`,
so that the use's null check tests `p`, as an element's address is mapped
to the pointer it was formed from.
