# CLANG-741: a read `(p->*pa)[i]` checks `p` for null only under `.indirection`

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the check is ours)
**Measured:** this branch's install of 2026-10-13 (`c879045565b3`; the only
CodeGen change since, CLANG-739's, does not reach this path)

## Reproducer

[`clang-741-null-mptr-array-read-leaf.cpp`](clang-741-null-mptr-array-read-leaf.cpp),
at `-std=c++26 -O0 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.access:quick_enforce`:

    struct S { int m; int arr[4]; };
    [[gnu::noinline]] int read(S *p, int (S::*pa)[4], int i) {
      return (p->*pa)[i];
    }
    int main() { return read(nullptr, &S::arr, 1); }   // NOT caught

Segfaults instead of trapping.  A read of an element of an array member is
followed by a load, so the null check of the object pointer `p` is the
`.access` leaf of `ub:expr.unary.dereference.nullptr`, as for `p->arr[i]`
(`p3100-null-split.cpp`, `shape_arr_access`) and for a read `p->*pm`.  But
`EmitArraySubscriptExpr` passes the "accessed" answer
(`P3100MemberAccessed`) to the array operand only when it is a
`MemberExpr`, not a `->*` access, so `EmitPointerToDataMemberBinaryExpr`
checks `p` as `.indirection`; under `.access` the only check left is the
load's, of the element's address `p + pa + 4 * i`, which is not null.

`(p->*ps).m`, a member of a base or a virtual base, a store, a compound
assignment and an increment through `p->*pm` already report `.access`, and
the address forms `.indirection`, as GCC does since its fix of the same
shape (GCC-788, gnu_gcc `74d63e9523f`).

Found by measuring the installed Clang for CLANG-740 (the mirrors of GCC's
`p3100-null-split-mptr-*.C`).  Watch test:
`clang/test/Contracts/OpenBugs/p3100-null-mptr-array-access.cpp`; the GCC
mirror is `g++.dg/contracts/cpp26/p3100-null-split-mptr-access.C` (`o5`),
which passes there.
