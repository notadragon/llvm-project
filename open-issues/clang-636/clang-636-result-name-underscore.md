# CLANG-636: a result name `_` is rejected beside a parameter or init-capture `_`

**Status:** Open, this branch.
**Kind:** defect.
**Affects:** measured 2026-10-06 on the branch install (`e7fb317a03cb`).
**Watch test:** `clang/test/Contracts/OpenBugs/result-name-underscore.cpp`.

## What is wrong

    int h(int _) post(_: true);                          // shadows parameter
    auto l = [_ = 0](int y) post(_: true) { return y; }; // shadows lambda capture

A result binding named `_` is name-independent ([basic.scope.scope]), and
[basic.scope.contract] exempts a name-independent result name from the
conflict rule.  Clang's `result-name-shadows-parameter.cpp` leaves the
parameter row out for this reason.

## Elsewhere

GCC accepts both (`result-name-shadows-parameter.C`,
`result-name-init-capture.C`); found from the EDG fork's M16b shapes.
