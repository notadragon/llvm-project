# CLANG-801: `(a + i)->*pm` through a conversion to a base is not checked

**Status:** Open here (branch-only: the P3100 check)
**Kind:** defect
**Upstream:** `--` (the P3100 checks are ours)
**Measured:** this branch's install of `1bec9777321a`, gnu_gcc's install
of the M88-GCC tree (`7ed1969fc68`), at -O0 and -O2, every leaf, and with
`-fsanitize=null` routed
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-null-ptrmem-base-arith.cpp`

## Symptom

`(a + i)->*pm` with `a` null is an indirection through `a + i`, checked for
null on `a` itself (DECISIONS.md E99 (a)), and is reported without a
conversion: `(sp + 1)->*pm` with `pm` an `int S::*`.  Where `pm` is a
member of a base of `a`'s class, `a + i` is converted to the base first,
and nothing is reported under any leaf:

```c++
struct P { int p; };
struct W2 { virtual void w2() {} void nw() {} int r; };
struct MW : P, W2 { int z; };
struct W1 { virtual void w1() {} int q; };
struct MV : W1, W2 { int z; };
struct S { int a; int b; };
struct Y { long y; };
struct DS : Y, S { int t; };
int rd(MV *mp, int W2::*m) { return (mp + 1)->*m; }               // 0
int *ad(DS *dp, int S::*m) { return &((dp + 1)->*m); }            // 0
void pf(MW *mp, void (W2::*p)()) { ((mp + 1)->*p)(); }            // 0
```

Polymorphic base or not, at offset zero or not, a read (`.access`), an
address (`.indirection`) or a call through a pointer to member function.
gnu_gcc reports each once, under the same leaves as without the
conversion.

## Cause

The left operand of `->*` is `ImplicitCastExpr <DerivedToBase>` over
`a + i`.  `EmitPointerToDataMemberBinaryExpr` and
`EmitCXXMemberPointerCallExpr` look for the pointer arithmetic
(`P3100IndirectedArith`) in the operand itself, ignoring parentheses only,
so the conversion hides it: the sum is not mapped to `a`
(`P3100ElementBase`), and the null check tests the converted pointer,
`a + i` (plus the base's offset), which is not null.  The conversion is a
null-preserving one (`CK_DerivedToBase`), so where the base is at a nonzero
offset its result is a new value even when `a + i` is mapped.

## Fix direction

Look through the derived-to-base conversion for the arithmetic, and map
the conversion's result to its operand (so to `a`) in `P3100ElementBase`.
