# CLANG-41: `void f(int i) pre([&]{ return ++i > 0; }())` is accepted

**Kind:** defect (accepts-invalid)
**Status:** Open -- found 2026-09-25 (review round #12, F1-clang10ae#a20)
**Affects:** `-fcontracts`; a by-reference lambda capture of a parameter (or
other local) inside the precondition of a free function, i.e. the eagerly
parsed path
**Workaround:** none needed for valid code
**GCC:** rejects all three ("increment of read-only reference 'i'")

## Symptom

[`lambda-modifies-param-in-pre.cpp`](lambda-modifies-param-in-pre.cpp): `f`
is accepted, so the predicate can modify `i`, which [expr.prim.id.unqual]
makes const there.  The result name in a free function's postcondition
(`g`) is not constified either.  The member-function precondition (`S::m`) and the
`contract_assert` (`f2`) forms are rejected correctly.

## Cause

Suspected, not instrumented: `ScopeWalker::doIt`
(`clang/lib/Sema/SemaContract.cpp`) ends with

```
SmallVector<ScopeEntry> Result{Scopes.rbegin(), Scopes.rend()};
Scopes = std::move(Result);
return Result;
```

returning the moved-from (empty) vector.  `getScopeEntries` therefore always
returns empty, `getInterveningScopeEntries` bails out on the empty result, and
`Sema::isUsageAcrossContract` answers false whenever it reaches the
intervening-scope walk.  Why the member and `contract_assert` forms are
still rejected (they go through the same walker) is not established.
Returning `Scopes` fixes the bug in `doIt` regardless; whether it alone
fixes `f` needs a build.

## Watch test

`clang/test/Contracts/OpenBugs/lambda-modifies-param-in-pre.cpp` (XFAIL),
mirrored in the GCC fork as an expected pass.
