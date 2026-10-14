# CLANG-744: `&q[i].n` checks `q` for null under `.access`

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the check is ours)
**Measured:** this branch's install of 2026-10-13 (`c879045565b3`; the
CodeGen changes since, CLANG-739's and CLANG-741's, do not reach this path)

## Reproducer

[`clang-744-null-subscript-member-address-leaf.cpp`](clang-744-null-subscript-member-address-leaf.cpp),
at `-std=c++26 -O0 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr.access:quick_enforce`:

    struct S { int m; int n; };
    [[gnu::noinline]] int *addr(S *q, int i) { return &q[i].n; }
    int main() { return addr(nullptr, 0) != nullptr; }   // traps

Traps, though only an address is formed: the null check of `q` in `&q[i].n`
is the `.indirection` leaf of `ub:expr.unary.dereference.nullptr`, as for
`&q->n` and `&(*q).n`.  `EmitCheckedLValue` emits the object expression of
a class member access with `TCK_MemberAccess`, and for a subscript calls
`EmitArraySubscriptExpr` with `Accessed` true (right for the bounds check:
the element must exist), whose null guard of the subscripted pointer always
reports `.access`.  With only `.indirection` configured, that guard is off
and the member access's own check tests the element's address `q + i`,
which is not null for a null `q` and `i != 0`, so it is missed (GCC misses
that case too; the subscript divergence is CLANG-745).  The same holds for
a subscript as the object expression of `.*` once CLANG-743 is fixed, and
for `&q[i][j].n`.

Found while measuring for CLANG-740.  Watch test:
`clang/test/Contracts/OpenBugs/p3100-null-subscript-member-address-leaf.cpp`.
