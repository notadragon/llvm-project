# CLANG-630: a P3098 capture naming a parameter pack unexpanded crashes

**Status:** Open, this branch.
**Kind:** defect.
**Affects:** measured 2026-10-06 on the branch install (`e7fb317a03cb`).
**Watch test:** `clang/test/Contracts/OpenBugs/p3098-unexpanded-pack-capture.cpp`.

## What is wrong

    template <class... T> int p3(T... xs) post [xs] (true) { return 0; }
    int main() { return p3(1, 2); }

    clang -cc1 -std=c++26 -fcontracts -fcontracts-p3098 -emit-llvm-only t.cpp
    Assertion `!T->isDependentType() && "should not see dependent types here"'
    failed.  (ASTContext::getTypeInfoImpl)

`xs` is a pack named unexpanded; the template definition should be
diagnosed as a lambda's `[xs]` is ("unexpanded parameter pack").  Without
the call nothing is reported.  An init-capture pack named unexpanded in the
predicate is diagnosed correctly (`p3098-unexpanded-pack-predicate.cpp`).

## Elsewhere

GCC: undiagnosed, then an ICE (GCC-638); EDG diagnoses it.
