# CLANG-643: a mutable lambda's copy of a P3098 capture is const

**Status:** Open, this branch (P3098 captures are ours).
**Kind:** defect.
**Affects:** measured 2026-10-06 on the M4 working tree.
**Watch test:** `clang/test/Contracts/OpenBugs/p3098-mutable-lambda-copies-capture.cpp`.

## What is wrong

    int k(int y) post [old = y] ([=]() mutable { return ++old > 1; }()) { return y; }

    error: cannot assign to variable 'old' with const-qualified type 'const int'
    note: variable 'old' declared const here

A postcondition capture is declared inside the contract assertion and P3098
exempts it from constification, so a lambda in the predicate that captures
it by copy gets a member of type `int`, which a mutable lambda may modify.
Clang gives the copy the type of the constified id-expression.  A
non-mutable lambda reading it is fine
(`clang/test/Contracts/Runnable/p3098-lambda-copies-capture.cpp`).
Presumably the capture of a `PostconditionCaptureDecl` across the contract
scope is treated like a variable declared outside the assertion
(`tryCaptureVariable` / `captureInLambda`).  Not yet located.

## Elsewhere

GCC accepts it (`g++.dg/contracts/cpp26/p3098-lambda-copies-capture.C`).
Found writing the mirrors of GCC's M4 fixes (GCC-640), 2026-10-06.
