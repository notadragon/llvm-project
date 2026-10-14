# CLANG-743: the object expression of a `.*` access is not checked for null

**Status:** Open here (branch-only: the check is a P3850 extension)
**Kind:** defect
**Upstream:** `--` (the check is ours)
**Measured:** this branch's install of 2026-10-13 (`c879045565b3`; the
CodeGen changes since, CLANG-739's and CLANG-741's, do not reach this path)

## Reproducer

[`clang-743-null-dot-mptr-object.cpp`](clang-743-null-dot-mptr-object.cpp),
at `-std=c++26 -O0 -fcontracts -fcontracts-p3100
-fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:quick_enforce`:

    struct S { int m; int n; };
    [[gnu::noinline]] int read(S *q, int S::*pm) { return (*q).*pm; }
    int main() { return read(nullptr, &S::n); }   // NOT caught

Segfaults instead of trapping, under the parent group or either leaf.
`EmitPointerToDataMemberBinaryExpr` emits the left operand of `.*` with a
plain `EmitLValue`, so the indirection `*q` (or the subscript `q[i]`) gets
no null check of its own; the only check left is the load's (or, for an
address, the reference binding's), of the member's address `q + pm`, which
is not null for a null `q` and a member at a nonzero offset.  The `->*`
form, `q->*pm`, checks `q` (`p3100-null-split-mptr.cpp`), and so does the
class member access `(*q).n` (through `EmitCheckedLValue` on its object
expression).  The leaves should follow `q->*pm`'s: `.access` for a read or
write of the member, `.indirection` for its address.

GCC catches `(*q).*pm` and `q[i].*pm`, read under `.access` and address
under `.indirection` (gnu_gcc's install of 2026-10-13).

Found while measuring for CLANG-740.  Watch test:
`clang/test/Contracts/OpenBugs/p3100-null-dot-mptr-object.cpp`.
