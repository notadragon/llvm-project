# CLANG-631: a repeated name in a P3098 capture list is accepted

**Status:** Open, this branch.
**Kind:** defect.
**Affects:** measured 2026-10-06 on the branch install (`e7fb317a03cb`).
**Watch test:** `clang/test/Contracts/OpenBugs/p3098-duplicate-capture.cpp`.

## What is wrong

    int p7(int x) post [y = x, y = x] (true) { return 0; }
    int p8(int x) post [x, x] (true) { return 0; }
    template <class... T>
    int p6(T... xs) post [...y = xs, ...y = xs] (true) { return 0; }

All three compile.  A name may appear only once in a capture list, as in a
lambda's ("'y' can appear only once in a capture list").

## Elsewhere

GCC rejects all three ("conflicts with a previous declaration",
`g++.dg/contracts/cpp26/p3098-duplicate-capture.C`); EDG rejects the pack
form (`p3098/errors`).
