# CLANG-515: P3097 interface (static-type) contracts are skipped in constant evaluation

**Kind:** defect (accepts-invalid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-4)
**Affects:** `-fcontracts-p3097`; a virtual call, evaluated in a constant
expression, to a function whose final overrider differs from the statically
named function that carries the contract
**Workaround:** none
**GCC:** correct -- "contract predicate is false in constant expression"

## Symptom

[`ce-virtual-interface-pre.cpp`](ce-virtual-interface-pre.cpp):
`B::f(int x) pre(x > 0)` is virtual, `D::f` overrides it with no contract, and
`constexpr int v = t();` calls `b.f(-1)` through a `B&` to a `D`.

```
Clang:  accepted
GCC:    error: contract predicate is false in constant expression
```

At run time Clang does check the interface precondition (`pre(x > 0) failed`).

## Cause

`HandleFunctionCall` (`clang/lib/AST/ExprConstant.cpp`) evaluates only
`Callee`'s contracts, and for a virtual call `Callee` is the final overrider
after devirtualization.

Fix direction: when the call was virtual, also evaluate the contracts of the
statically named function (the MemberExpr's decl / `CallRef::OrigCallee`), in
the order CodeGen's P3097 wrapper uses.  CLANG-103 lists the missing
"P3097 enforce-at-CE vs runtime" test.

## Watch test

`clang/test/Contracts/OpenBugs/constexpr-virtual-interface-pre.cpp` (XFAIL),
mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-constexpr-virtual-interface-pre.C`.
