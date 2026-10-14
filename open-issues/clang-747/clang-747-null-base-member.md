# CLANG-747: a member of a base class used through a null pointer is not checked

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the check is ours); stock `-fsanitize=null` has the same
hole, CLANG-748 ([`../../bug-reports/clang-748/`](../../bug-reports/clang-748/clang-748-ubsan-null-base-member.md))
**Measured:** this branch's install of 2026-10-14 (`7ac5c2206fea`; the only
commits since are tracker edits), at -O0

## Reproducer

[`clang-747-null-base-member.cpp`](clang-747-null-base-member.cpp), at
`-std=c++26 -O0 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe`
(libc++ and the contracts runtime):

    struct B0 { int z; };
    struct B { int b; };
    struct D : B0, B { int x; };    // B at offset 4
    struct VB : virtual B { int x; };
    [[gnu::noinline]] int *nonvirtual(D *p) { return &p->b; } // NOT reported
    [[gnu::noinline]] int virt(VB *p) { return p->b; }        // NOT reported
    int main() { nonvirtual(nullptr); return virt(nullptr); }

Prints nothing and segfaults in `virt`, reading the virtual base offset
through the null pointer's vptr.

## What goes wrong

A member of a base class named through an object of a derived class (`p->b`,
`(*p).b`, `p->f()`, `B &r = *p`, `static_cast<B &>(*p).b`) is an access of
the base subobject, so the AST converts the object expression to the base
first (`CK_UncheckedDerivedToBase`, or a glvalue `CK_DerivedToBase`), and
the use's null check -- in `EmitMemberExpr`, `EmitCheckedLValue`, the member
call, the reference binding -- is emitted on the *converted* address:

* **A virtual base**: the conversion loads the base's offset through the
  object's vptr before any check, so the program faults first and nothing is
  reported, under either leaf.
* **A base at a nonzero offset**: the converted address `p + 4` is not null,
  so the check never fires.
* **A base at offset 0** is reported, by accident of the offset.
* **A member subobject as the object expression** (`p->d.b`, `d` of class
  type, `b` a member of a base of it): the cast hides the member access from
  `EmitCheckedLValue`, so `p` is checked with the wrong leaf (`.indirection`
  for a read) and, at offset 0, `&p->d` is checked again -- reported twice
  (`p->d.b`, `p->d.f()`, a reference bound to `p->d.b`).
* **A subscript or a loaded pointer as the object expression** (`q[i].b`,
  `(*pp)->b`): missed as above.
* **`.*` with a pointer to a member of a base** (`(*p).*pm`, `((*p).*pmf)()`):
  missed as above.  `p->*pm` and `(p->*pmf)()` convert with a null check of
  their own and are reported, but under the use's leaf, where for a virtual
  base the offset load makes every use an access.
* **`(a + N)->b`** with `a` an array of known bound: the
  `ub:expr.unary.dereference.invalid.known` check of `a + N` is skipped
  (`getP3100IndirectedArith` sees the cast, not the arithmetic).

GCC reports every form once, measured on the installed GCC (gnu_gcc
`751e04e3680`) at -O0 and -O2: a virtual base's member under `.access`
in every form (the offset load reads `*p`), a nonvirtual base's member
under the leaf of its use, as for a member of the class itself; and it
checks `(a + N)->b`.

## Fix direction

Check the object expression *before* its conversion to the base, as the use
would check it unconverted, and not again after: `EmitCheckedLValue`
checks a glvalue conversion's operand recursively; the pointer and glvalue
conversions (`EmitPointerWithAlignment`, `EmitCastLValue`) check their
operand for null when the use (member access, member call, reference
binding, `.*` call) names them.  A virtual base makes the check `.access`.

Watch test: `clang/test/Contracts/OpenBugs/p3100-null-base-member.cpp`
(every form under the group, `.access` and `.indirection`, counted in one
run).  Found by M58-GCC (the virtual base forms); the nonvirtual, member
subobject, subscript, `.*` and `invalid.known` forms were found measuring
it (M59-Clang).
