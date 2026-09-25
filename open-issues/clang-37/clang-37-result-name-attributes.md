# CLANG-37: `post (r [[maybe_unused]] : r > 0)` is rejected

**Kind:** defect (rejects-valid)
**Status:** Open -- found 2026-09-25 (review round #12, C-bugtrail#61)
**Affects:** `-fcontracts`; a result name carrying an attribute-specifier-seq
**Workaround:** drop the attribute from the result name
**GCC:** accepts it

## Symptom

[`result-name-attributes.cpp`](result-name-attributes.cpp):

```
error: use of undeclared identifier 'r'
error: an attribute list cannot appear here
error: expected ')'
```

## Cause

The grammar is `result-name-introducer: attributed-identifier :`, as the
comment above `Parser::ParseContractSpecifierSequence`
(`clang/lib/Parse/ParseContracts.cpp`) itself says.  But
`Parser::ParseFunctionContractSpecifierImpl` recognises a result name only as
`identifier` immediately followed by `:` (`Tok.is(tok::identifier) &&
NextToken().is(tok::colon)`), so with an attribute in between the identifier
is parsed as the start of the predicate.  The attribute-specifier-seq after
the identifier needs to be parsed (and applied to the `ResultNameDecl`)
before the colon test.

## Watch test

`clang/test/Contracts/OpenBugs/result-name-attributes.cpp` (XFAIL), mirrored
in the GCC fork as an expected pass.
