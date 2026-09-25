# CLANG-44: `post[1](x > 0)` gives a spurious "use of undeclared identifier 'x'"

**Kind:** defect (diagnostic cascade)
**Status:** Open -- found 2026-09-25 (review round #12, F1-clang10ae#d48)
**Affects:** `-fcontracts-p3098`; a postcondition capture list that fails to
parse through any path other than the default-capture ones
**Workaround:** fix the first error
**GCC:** no cascade about `x` (it reports four follow-on syntax errors
instead: "expected ']'/'('/')'/initializer before ...")

## Symptom

[`postcondition-capture-error-recovery.cpp`](postcondition-capture-error-recovery.cpp),
line for `k`:

```
error: expected identifier
error: use of undeclared identifier 'x'
```

The default-capture lines (`f`, `g`, `h`) give only the legitimate
diagnostics.

## Cause

`Parser::ParsePostconditionCaptures` (`clang/lib/Parse/ParseContracts.cpp`)
has two error polarities.  The default-capture rejections skip to `]` and
return false (no error), so the caller goes on to parse the predicate inside
the contract and parameter scope.  The "expected identifier" path (and a bad
initializer, and a missing `]`) returns true, and
`Parser::ParseFunctionContractSpecifierImpl` then returns `StmtError()`
without consuming `( x > 0 )`.  The contract loop in
`Parser::ParseContractSpecifierSequence` stops, its parameter scope closes,
and the leftover `(x > 0)` is parsed as a parenthesized initializer of the
declaration, outside that scope.  (With a predicate that names nothing,
`post[1](1)`, the follow-on error is "illegal initializer (only variables can
be initialized)", plus "expected ';'" if a body follows.)  Recovering like the default-capture paths (skip to `]`, return false)
would fix it.

## Watch test

`clang/test/Contracts/OpenBugs/postcondition-capture-error-recovery.cpp`
(XFAIL), mirrored in the GCC fork as an expected pass that pins the absence
of any "not declared" error.
