# CLANG-773: a class copied from an array element is checked as if not accessed

**Status:** Open here (branch-only: the checks are a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the checks are ours)
**Measured:** this branch's install of 2026-10-15 (`b201991a1aa8`), at -O0
and -O2

## Reproducer

[`clang-773-null-subscript-copy.cpp`](clang-773-null-subscript-copy.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.access:observe`:

    struct S { int a, b; };
    struct HS { int x; S sa[2]; };
    void f(S *sp, S &s) { s = sp[1]; }        // NOT reported (not checked)
    void g(HS *hp, S &s) { s = hp->sa[1]; }   // NOT reported (.indirection instead)

## What goes wrong

The source of a class's trivial copy is the glvalue under a qualification
conversion (`const S`).  CLANG-766 taught `EmitCheckedLValue` to look
through it for a member access, but not for a subscript: the subscript is
emitted by `EmitLValue` as an unaccessed one.  So:

* an element of a null pointer copied (`s = sp[1]`, `S s2 = sp[1]`, by
  value, returned; `std::move(sp[1])` is right) is not checked at all --
  an accessed `sp[i]` checks `sp`, an unaccessed one does not, and the
  element's address `sp + 1` is not null;
* an element of a member array copied (`s = hp->sa[1]`) checks `hp` under
  `.indirection`, the member access told that no load follows;
* the first element at the object's address (`s = hp->sa[0]`, and an empty
  class's `e = hp->ea[0]`) is reported twice, the element's own address
  being checked again;
* an empty class copied from `ep[1]` is not checked (E86 (a):
  `.indirection`), nor an empty virtual base copied from `vp[1]` (E94 (b):
  `.access`), and one from `hp->va[1]` is `.indirection`;
* the bounds check of a class copied from the element one past the end of
  an array of known bound, `S s2 = sa[2]`, is
  `ub:expr.unary.dereference.invalid.known` (an unaccessed subscript),
  where a scalar read and a store are `.known.subscript`, as in GCC.

## Expected

Each null pointer reported once, `.access` for a class copied (`sp`
itself for `sp[i]`), `.indirection` for an empty class, `.access` for an
empty virtual base; `S s2 = sa[2]` under `.known.subscript`.  The bounds
leaf of an empty class copied from or stored to `ea[2]` is DECISIONS.md
E95 (CLANG-774).  GCC checks the element's address for `sp[i]` (the
CLANG-745 divergence); its other forms are gnu_gcc GCC-820.

## Watch tests

`clang/test/Contracts/OpenBugs/p3100-null-subscript-copy.cpp` and
`clang/test/Contracts/OpenBugs/p3100-subscript-copy-bounds.cpp` (XFAIL).
