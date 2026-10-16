# CLANG-778: an indirection through `p + c` is checked on `p + c`

**Status:** Open here (branch-only: the checks are a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the checks are ours)
**Measured:** this branch's install of 2026-10-15 (`4d44363fadf3`), at -O0
and -O2

## Reproducer

[`clang-778-null-pointer-arith-constant.cpp`](clang-778-null-pointer-arith-constant.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe`:

    int read(int *ip) { return *(ip + 1); }       // NOT reported
    int member(S *sp) { return (sp + 1)->a; }     // NOT reported

## What goes wrong

The null check of an indirection is made on the address it designates,
and for `*(p + c)` that is `p + c`, not null for a nonzero constant `c`
even where `p` is.  No form is reported under any leaf: a scalar read or
stored to (also `*(c + p)`, `*(p - c)`, a constant variable), a member
read or stored to (`(p + c)->a`, `(*(p + c)).a`, an element of an array
member), the address of the element or of a member, a reference bound to
either, a class copied from or stored to it, an empty class copied or
stored, a member function called (also virtually), `(p + c)->*pm`, a
member read through a vtable pointer, a discarded `*(p + c)`.

## Expected

DECISIONS.md E99 (a): an indirection `*(p + c)` with a constant `c` is
checked on `p` in every form, as `p[c]` is (E97 (c)): `.access` where an
object is read or written, `.indirection` otherwise, reported once.  The
non-constant `*(p + i)` and chains (`*(p + 1 + 2)`, `(p + 1)[i]`) are
CLANG-782, DECISIONS.md E103.  gnu_gcc's half is GCC-828.

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-pointer-arith-constant.cpp`
(XFAIL).
