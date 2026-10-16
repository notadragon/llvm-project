# CLANG-784: a read or write through an explicit `*this` is checked for null

**Status:** Open here (branch-only: the checks are a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the checks are ours)
**Measured:** this branch's install of 2026-10-16 (`8aa01a99ba27`), at -O0
and -O2

## Reproducer

[`clang-784-null-this-read.cpp`](clang-784-null-this-read.cpp), at
`-std=c++26 -fcontracts -fcontracts-p3100 -O0
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe`:

    struct T { int a; int dr() { return (*this).a; } };
    tp->dr();   // tp null: reported twice, .indirection then .access

## What goes wrong

A member function called through a null pointer is reported once, under
`.indirection`, where it is called, and a read through `this` by name or
through `this->` is not checked again (upstream's member-access paths skip
the null check of a wrapped `this`).  But a read or write spelled with an
explicit indirection through `this` reaches `EmitCheckedLValue` with the
glvalue `*this` (or `this[i]`), which is not a member access through
`this`, and is null-checked as any other: `(*this).a` read or stored to,
an element of an array member or a member of a member through `(*this).`,
`this->*pm`, `(*this).*pm`, `this[0].a`, a member of a base or a virtual
base through `(*this).` or a cast of `*this`, and a trivial copy of
`*this` -- `T t2 = *this`, the `[*this]` capture's copy, `*this` moved (a
cast, `std::move`) or passed by value, an assignment to or from `*this`, a
copy of a base of it -- also in a lambda capturing `this`.  At -O0 each is
reported a second time, under `.access` (twice under the whole group); at
-O2 `this` is known not to be null and the check folds away, so once.
Found 2026-10-16 (M77-Clang) mirroring gnu_gcc's
`p3100-null-this-read.h` (`(*this).a`, the `[*this]` capture and `T t2 =
*this`; M76-GCC measured those three); the other forms are Clang's.

## Expected

DECISIONS.md E100 (a): a read or write through `this` in the member
function called is never checked; the call is reported once, under
`.indirection`, at every level.  An indirection through `this` that reads
or writes nothing (a reference bound to `*this`, `&(*this).a`) is
DECISIONS.md E106 (open, CLANG-785), not this row.

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-this-read.cpp` (XFAIL).
