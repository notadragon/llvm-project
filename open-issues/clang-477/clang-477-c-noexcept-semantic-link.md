# CLANG-477: A noexcept_* semantic in C fails to link

**Kind:** defect
**Status:** Open -- found 2026-09-25 (review round #12, while mirroring GCC-90)
**Affects:** `-fcontracts-p4299 -fcontracts-p4298` in a C compile with
`-fcontract-evaluation-semantic=noexcept_observe` or `noexcept_enforce`
**Workaround:** use `observe`/`enforce` in C
**GCC:** also wrong -- warns that `-fcontracts-p4298` is C++-only, ignores
it and clamps the semantic to `observe`

## Symptom

[`c-noexcept-semantic-link.c`](c-noexcept-semantic-link.c):

```
undefined reference to `__cxa_contract_violation_pre_noexcept_observe_pf_noexcept'
```

## Cause

The driver accepts `-fcontracts-p4298` for C, and C codegen then picks a
C++-ABI entry point by name (`GetCxaEntryPointName` in
`clang/lib/CodeGen/CGContracts.cpp` builds
`__cxa_contract_violation_<kind>_<sem>_<mode>_noexcept`), which no library
provides for C.

Ruling (user decision, 2026-09-25, `p3850impl/DECISIONS.md` A5): the D4298
noexcept semantics are supported in C as an extension (D4299 should mention
them, but the C standard itself will not require them).  Making
`-fcontracts-p4298` C++-only was rejected.  So C codegen must route the
noexcept semantics to the C runtime's noexcept helper
(`__c_contract_check_noexcept` in `libcontracts/c_api.c`, which dispatches
through the terminate-on-throw barrier), and the handler must see semantic 6
or 7.

## Watch test

`clang/test/Contracts/OpenBugs/c-noexcept-semantic-link.c` (XFAIL), mirrored
in the GCC fork, where it is the (also failing) watch test for GCC's own
defect.
