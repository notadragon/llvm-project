# CLANG-640: the postcondition const-parameter diagnostic names a parameter "(null)"

**Status:** Open, this branch.
**Kind:** defect.
**Affects:** measured 2026-10-06 on the branch install (`e7fb317a03cb`).
**Watch test:** `clang/test/Contracts/OpenBugs/postcondition-unnamed-param-diagnostic.cpp`.

## What is wrong

    void r(const int b) post(b > 0);
    void r(int);

    error: parameter (null) referenced in contract postcondition must be
    declared const

The redeclaration's parameter is unnamed, and the diagnostic formats its
(null) name.  It should name the parameter from the declaration with the
postcondition (`b`), or say "parameter 1".

## Elsewhere

GCC says "value parameter '<anonymous>' used in a postcondition must be
const" (`g++.dg/contracts/cpp26/postcondition-unnamed-param-redecl.C`):
no garbage, though it does not name `b` either.  Found by
the M0-M4 audit of the EDG tests, 2026-10-06.
