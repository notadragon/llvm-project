# CLANG-610: Modifying the result name through a lambda in a late-parsed contract gets the generic diagnostic

**Kind:** defect (diagnostic quality)
**Status:** Open -- found 2026-09-29 (batch 98: free functions' contracts
became late-parsed with CLANG-519, which moved them onto the member path)
**Affects:** `-fcontracts`; a postcondition of any function whose predicate
modifies the result name through a by-reference lambda capture
**Workaround:** none needed; the program is rejected either way
**GCC:** no counterpart (its diagnostic has no contract-specific form)

## Symptom

[`late-parse-result-name-lambda-diag.cpp`](late-parse-result-name-lambda-diag.cpp):
`int g() post(r: [&] { return ++r > 0; }())` and the member-function form
report "read-only variable is not assignable" rather than "cannot assign to
variable 'r' because it is considered 'const' inside of a contract", which
the eager parse gave a free function before CLANG-519.

## Cause

`Sema::isUsageAcrossContract` (`clang/lib/Sema/SemaContract.cpp`) answers the
lambda case only on the eager path (`CSR->HadNoFunctionScope`).  A
late-parsed contract is parsed inside a pushed function scope, so the question
falls to `getInterveningContractEntry`, whose `ScopeWalker::doIt` returns an
empty result (CLANG-608); the use is not marked across the contract, the
`DeclRefExpr` is not constified, and `CheckForModifiableLvalue` falls back to
the generic message.  A parameter gets the capture-based contract message by
another route and is unaffected.

## Watch test

`clang/test/Contracts/OpenBugs/late-parse-result-name-lambda-diag.cpp`
(XFAIL).  No GCC mirror.
