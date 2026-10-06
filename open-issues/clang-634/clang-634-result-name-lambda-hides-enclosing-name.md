# CLANG-634: a lambda's result name hides an enclosing variable after the lambda

**Status:** Open, this branch.
**Kind:** defect.
**Affects:** measured 2026-10-06 on the branch install (`e7fb317a03cb`).
**Watch test:** `clang/test/Contracts/OpenBugs/result-name-lambda-hides-enclosing-name.cpp`.

## What is wrong

    int q() {
      int r = 1;
      auto l = [](int y) post(r: r > 0) { return y; };
      return r + l(1);    // error: use of undeclared identifier 'r'
    }

The result name belongs to the postcondition's own scope.  After the
lambda-expression `r` must find the local again; Clang leaves the result
name in effect for the rest of the enclosing scope (the lambda's own call
arguments, a later `[&]` lambda).  A block-scope function declaration or a
local-class member with the same result name does not do it.  Probably the
same scoping fault as CLANG-635.

## Elsewhere

GCC is right (`g++.dg/contracts/cpp26/result-name-lambda-enclosing-scope.C`);
found from the EDG fork's M16b shapes.
