# CLANG-632: a lambda whose only contract specifier is discarded in an instance asserts

**Status:** Open, this branch.
**Kind:** defect.
**Affects:** measured 2026-10-06 on the branch install (`e7fb317a03cb`).
**Watch test:** `clang/test/Contracts/OpenBugs/p4283-lambda-only-contract-discarded.cpp`.

## What is wrong

    template <class T> concept Int = __is_same(T, int);
    template <class T> constexpr int l1(T t) {
      auto a = [](T x) pre requires Int<T> (x > 0) { return 1; };
      return a(t);
    }
    static_assert(l1(-1.5) == 1);

    clang -cc1 -std=c++26 -fcontracts -fcontracts-p4283 -fsyntax-only t.cpp
    SemaContract.cpp: Sema::ActOnFinishContractSpecifierSequence:
    Assertion `(!Contracts.empty() || IsInvalid) && "Expected at least one
    contract"' failed.

In the `double` instance the only contract specifier is discarded (its
requires-clause is unsatisfied), leaving an empty sequence, which the
lambda's instantiation path still hands to
`ActOnFinishContractSpecifierSequence`.  Two of the other contract
collection sites already accept the `NullStmt` a discarded contract leaves;
this one does not.  A generic lambda and a local-class member in the same
position are fine (checked 2026-10-06, `p4283-requires-constexpr-routes.cpp`).

## Elsewhere

GCC compiles it (`g++.dg/contracts/cpp26/p4283-lambda-only-contract-discarded.C`);
EDG too (`p4283/requires_constexpr.sft.cpp`).
