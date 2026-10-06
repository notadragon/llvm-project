# CLANG-633: `-Wunused-but-set-parameter` for a parameter used only in a contract

**Status:** Open, this branch.
**Kind:** defect.
**Affects:** measured 2026-10-06 on the branch install (`e7fb317a03cb`).
**Watch test:** `clang/test/Contracts/OpenBugs/param-set-used-in-contract.cpp`.

## What is wrong

    int f(int i) pre (i > 0) { i = 2; return 0; }
    int g(int i) post [j = i] (r: r != j) { i = 2; return 0; }

    clang -std=c++26 -fcontracts -fcontracts-p3098 -Wall -Wextra -fsyntax-only t.cpp
    warning: parameter 'i' set but not used [-Wunused-but-set-parameter]   (both)

The precondition's predicate and the P3098 capture's initializer read `i`,
so it is used.  The warning's analysis presumably sees only the body.

## Elsewhere

GCC does not warn (`g++.dg/contracts/cpp26/param-set-used-in-contract.C`);
EDG fixed the same (its EDG-74).
