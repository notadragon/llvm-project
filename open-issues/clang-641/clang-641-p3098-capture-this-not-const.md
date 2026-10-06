# CLANG-641: a P3098 capture initialized from `this` is not a pointer to const

**Status:** Open, this branch (P3098 captures are ours).
**Kind:** defect.
**Affects:** measured 2026-10-06 on the branch install.
**Watch test:** `clang/test/Contracts/OpenBugs/p3098-capture-this-not-const.cpp`.

## What is wrong

    struct S {
      int m;
      void u() post [p = this] (++p->m > 0);   // accepted
    };

A postcondition capture's initializer is part of the contract assertion,
so `this` there has the type pointer to const ([expr.prim.this]).  P3098
(notadragon_wg21 `D3098R3`, "const-ification") exempts only the captures
themselves from constification; an entity declared outside the assertion is
constified in a capture's initializer as anywhere else (its example: `post
[j = ++i] (j)` is an error).  So `p` is a `const S *` and `++p->m` must be
rejected.  Clang deduces `S *`.

## Elsewhere

GCC rejects it (`g++.dg/contracts/cpp26/lambda-this-modifies-object.C`,
since M4's GCC-641 fix).  Found while fixing GCC-641, 2026-10-06.
