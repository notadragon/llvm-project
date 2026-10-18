# CLANG-800: a virtual call through `.*` on a base conversion is checked under `.indirection`

**Status:** Open here (branch-only: the leaf is the P3100 check's)
**Kind:** defect
**Upstream:** `--` (the P3100 checks are ours)
**Measured:** this branch's install of `1bec9777321a`, gnu_gcc's install
of the M88-GCC tree (`7ed1969fc68`), at -O0 and -O2, every leaf
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-null-pmf-base.cpp`

## Symptom

A call through a pointer to member function of a polymorphic base class
`W2` on the object a null pointer points to, through `.*` -- the object
converted to the base first -- takes no leaf from the pointer's virtual
bit:

```c++
struct P { int p; };
struct W2 { virtual void w2() {} void nw() {} int r; };
struct MW : P, W2 { int z; };
typedef void (W2::*WPM)();
void dot(MW *mp, WPM p) { ((*mp).*p)(); }        // p = &W2::w2: .indirection
void sub(MW *mp, WPM p) { (mp[1].*p)(); }        // likewise
void arr(MW *mp, WPM p) { ((*(mp + 1)).*p)(); }  // likewise
```

A virtual `p` reads the vtable pointer through the object pointer, so the
call is `.access` (DECISIONS.md E102 (a)); a non-virtual one `.indirection`.
Here both are reported under `.indirection` (and not at all with only
`.access` configured), for a base at offset zero (`MW`'s primary base) and
at a nonzero offset (`MV : W1, W2`).  Through `->*`, `(mp->*p)()`, and on a
member subobject, `(hp->mw.*p)()`, the leaf is right.  gnu_gcc: `.access`
for a virtual `p` in every form (GCC-864, fixed in M88-GCC).

## Cause

`EmitCXXMemberPointerCallExpr` names the conversion of `.*`'s object to
the base in a `P3100BaseConversionUse`, so that the object is checked
before it is converted; the conversion makes that check at once, as a
member call's (`.indirection`), and the call's own type check then skips
its null check.  The leaf-by-value path (the check made once the pointer
to member function is evaluated, under the leaf its virtual bit selects)
is taken only when the call's type check makes the null check, and the
member-subobject path (`P3100DeferNull`) only for a member subobject.

## Fix direction

Defer the conversion's null check too (its `P3100BaseConversionUse`
carries a `DeferNull`), so that it is made after the pointer to member
function is evaluated, in both arms, with the -fsanitize=null check moved
with it (DECISIONS.md E111 (a)).
