# CLANG-637: a parameter named only in a discarded member access in a postcondition must be const

**Status:** Open, this branch.
**Kind:** defect.
**Affects:** measured 2026-10-06 on the branch install (`e7fb317a03cb`).
**Watch test:** `clang/test/Contracts/OpenBugs/postcondition-discarded-member-access.cpp`.

## What is wrong

    struct S { int m; };
    void mem(S s) post((s.m, true)) {}
    error: parameter 's' referenced in contract postcondition must be declared const

The potential results of `s.m` include `s`; as a discarded-value
expression with no lvalue-to-rvalue conversion it does not odr-use `s`
([basic.def.odr]), so the const requirement ([dcl.contract.func]) does not
apply.  Also `((void)s.m, true)` and `(t.in.m, true)`.

## Elsewhere

GCC rejects too (GCC-650, stock); the EDG front end accepts
(`sema/postcondition_discarded_params`).  Found by the M0-M4 audit of the
EDG tests, 2026-10-06.
