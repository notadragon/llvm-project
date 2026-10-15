# CLANG-772: a conversion of a member object to a virtual base is reported under `.indirection`

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the leaf split is ours)
**Measured:** this branch's install of 2026-10-15 (`b201991a1aa8`), at -O0
and -O2

## Reproducer

[`clang-772-null-vbase-member-conversion.cpp`](clang-772-null-vbase-member-conversion.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.access:observe`:

    struct E {};
    struct VE : virtual E { int v; };
    struct HV { int x; VE ve; };
    E *f(HV *hp) { E &r = hp->ve; return &r; }   // NOT reported (.indirection instead)
    E *g(VE *vp) { E &r = vp[1]; return &r; }    // NOT reported (not checked)

## What goes wrong

By DECISIONS.md E94 (b) every conversion to a virtual base is `.access`,
whether or not its offset is read through the pointer.  A glvalue
conversion whose operand is a member access -- `E &r = hp->ve`,
`&static_cast<E &>(hp->ve)`, a discarded `static_cast<E &>(hp->ve);`,
`(*hp).ve`, `hp->*pm`, a non-empty virtual base (`B &r = hp->vb`), a member
function of one called (`hp->vb.f()`) -- is emitted by `EmitCastLValue`,
whose operand's member access is told no load or store follows, so `hp` is
checked under `.indirection`; a copy (`e = hp->ve`) goes through
`EmitCheckedLValue` and is already `.access`.  When the operand is an
element of a member array (`hp->va[1]`) the same holds; when it is an
element of the null pointer itself (`E &r = vp[1]`,
`static_cast<E &>(vp[1]);`), the subscript is emitted as unaccessed, so
`vp` is not checked, and the conversion's check is made on the element's
address, which is not null.

## Expected

One report per form under `.access`, none under `.indirection`.  GCC
reports the binding and the address under `.indirection` (gnu_gcc
GCC-818), and the other forms are owed to it (GCC-820).

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-vbase-member-bind.cpp` (XFAIL;
also gnu_gcc's `p3100-null-vbase-member-bind.C` forms).
