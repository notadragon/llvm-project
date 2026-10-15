# CLANG-762: a trivial copy of an empty class through a null pointer is reported under `.access`

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the leaf split is ours)
**Measured:** this branch's install of 2026-10-14 (`77a97b5653f3`), at -O0
and -O2

## Reproducer

[`clang-762-null-empty-class-copy-leaf.cpp`](clang-762-null-empty-class-copy-leaf.cpp),
at `-std=c++26 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.indirection:observe`
(libc++ and the contracts runtime):

    struct E {};
    void f(E *ep, E &e) { *ep = e; }          // NOT reported (ep null)
    void g(E *ep) { E e2 = *ep; (void)e2; }   // NOT reported

Both are reported under `ub:expr.unary.dereference.nullptr.access` instead.

## What goes wrong

`EmitTypeCheck` assigns every `TCK_Load` and `TCK_Store` null check to the
`.access` leaf.  The trivial copy or move of an empty class, assigned to
`*ep` (`*ep = e`, `*ep = E()`) or copied or moved from it (`e = *ep`,
`E e2 = *ep`, `E e2 = std::move(*ep)`), reaches it as such a load or store,
but it reads and writes no object: the class has no member, so the
implicitly defined copy is a no-op ([class.copy.ctor], [class.copy.assign]:
memberwise).  By DECISIONS.md E86 an indirection whose result is not
accessed is `.indirection`.

## Expected

One report per form under `.indirection` and none under `.access`; a class
with a member stays `.access`.  GCC reports the assignments to `*ep` under
`.indirection` (measured on the installed GCC); it does not check the
copies from `*ep` at all, owed to gnu_gcc.

## Watch test

`clang/test/Contracts/OpenBugs/p3100-null-empty-class-copy.cpp` (XFAIL).

## Found by

M67-Clang (2026-10-14), comparing the leaves of class copies through a null
pointer with GCC while measuring CLANG-760.
