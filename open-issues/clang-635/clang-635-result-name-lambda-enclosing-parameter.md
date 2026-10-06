# CLANG-635: a lambda's result name named like an enclosing function's parameter is rejected

**Status:** Open, this branch.
**Kind:** defect.
**Affects:** measured 2026-10-06 on the branch install (`e7fb317a03cb`).
**Watch test:** `clang/test/Contracts/OpenBugs/result-name-lambda-enclosing-parameter.cpp`.

## What is wrong

    int p(int x) {
      auto l = [](int y) post(x: x > 0) { return y; };
      return l(1);
    }

    error: declaration of result name 'x' shadows parameter

[basic.scope.contract] makes a result name conflict only with the
parameters of the function the postcondition belongs to (here the lambda)
and that lambda's init-captures; the enclosing function's parameter is in
an outer scope and is simply hidden.  Also in a member function.  Probably
the same scoping fault as CLANG-634.

## Elsewhere

GCC is right (`g++.dg/contracts/cpp26/result-name-lambda-enclosing-scope.C`);
found from the EDG fork's M16b shapes.
