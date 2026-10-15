# CLANG-767: a null dereference bound to a reference is reported again through the reference

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--`
**Measured:** this branch's install of 2026-10-15 (`a53ab5a1ea22`), at -O0
and -O2

## Reproducer

[`clang-767-null-reference-rebind.cpp`](clang-767-null-reference-rebind.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe`:

    int &id(int &r) { return r; }
    int f(int *p) { return id(*p); }   // 3 reports at -O0, 1 at -O2
    int g(int *p) { int &r = *p; const int &r2 = r; return r2; }  // 2

## What goes wrong

A glvalue that is already a reference -- a reference variable or
parameter, a call returning a reference -- indirects through nothing: if
it refers to no object, that was reported where the reference was bound
(the GCC-793/CLANG-742 rule: one null dereference, one report).  Clang
checks it again:

* `EmitReferenceBindingToExpr` type-checks every binding, so a reference
  bound to a reference (`return r`, `const int &r2 = r`,
  `int &&r2 = std::move(r)`, `static_cast<int &&>(r)`, `id(r)`) is checked
  under `.indirection`, and the conversion of a reference to a base
  (`B &b = d`, also a virtual base, `B &b = did(*dp)`) is checked before it
  converts;
* `EmitCheckedLValue` skips only a bare `DeclRefExpr`, so the copy of a
  class through a reference (`S s2 = r`, the source under a qualification
  conversion) and every access through the reference a call returns
  (`id(*p)` read, stored to, `sid(*sp).m`, `sid(*sp).f()`, `S s2 =
  sid(*sp)`) are checked again under `.access` -- only at -O0, since the IR
  declares the returned reference `nonnull` and the optimizer folds the
  check away at -O2.

Clang does not check a read through a reference variable (`int &r = *p;
return r;`, CLANG-749, a divergence: GCC checks it, GCC-795), so the extra
reports are also inconsistent between forms and optimization levels.

## Expected

One report per null dereference, under `.indirection`, at the binding of
`*p`; nothing for the reference's later uses, at every optimization level
(Clang's CLANG-749 model).  GCC no longer checks a binding to a glvalue
that is already a reference (gnu_gcc `990b2b6a85b`) but checks the
accesses through one (GCC-795), so it reports `id(*p)` read twice at -O0
-- the CLANG-749 divergence.

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-reference-rebind.cpp` (XFAIL);
`rebind_id` / `rebind_const` in
`clang/test/Contracts/OpenBugs/p3100-null-binding-read.cpp`.

## Found by

M69-Clang (2026-10-15), from M68-GCC's measurement (CLANG-765: `id(*p)` 3
reports, `const int &r2 = r` 2).
