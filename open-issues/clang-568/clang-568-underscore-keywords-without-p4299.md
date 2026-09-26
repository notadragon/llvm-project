# CLANG-568: `_Pre` / `_Post` / `_ContractAssert` are keywords in every C++ compile with contracts on

**Kind:** defect (low; the spellings are reserved identifiers, so this is an
unasked-for extension rather than a conformance break)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-18;
ruled in DECISIONS.md I3)
**Affects:** C++ with `-fcontracts` (or any flag that sets
`LangOpts.Contracts`) and without `-fcontracts-p4299`
**Workaround:** do not use these spellings as identifiers
**GCC:** correct on this point (plain identifiers without
`-fcontracts-p4299`); GCC has the other half open -- `-fcontracts-p4299` in a
C++ compile is ignored, so they never become keywords in C++ (GCC-99 in that
fork)

## Ruling

DECISIONS.md I3 (2026-09-25):

> **Answer:**  b, only with -fcontracts-p4299 (but in either language)
> because these are real keywords, not implementation keywords.

## Symptom

[`underscore-keywords-without-p4299.cpp`](underscore-keywords-without-p4299.cpp),
`-std=c++26 -fcontracts`:

```
int _Pre = 1, _Post = 2, _ContractAssert = 3;
  -> error: expected unqualified-id
     error: expected expression            (the use on the next line)

void f(int x) _Pre(x > 0) {}     (with -DUSE; f(-1) at run time)
  -> "pre(x > 0) failed", abort   -- a precondition, not an error
```

## Cause

`getKeywordStatus` (`clang/lib/Basic/IdentifierTable.cpp`), case
`KEYCONTRACTS`: returns `KS_Enabled` for
`LangOpts.Contracts || LangOpts.ContractsP4299`.  The three spellings are
declared with `CONTRACTS_KEYWORD` in `clang/include/clang/Basic/TokenKinds.def`,
which is also used for the C++ contract keywords.

Fix direction: give `_Pre`, `_Post` and `_ContractAssert` their own keyword
flag enabled only by `LangOpts.ContractsP4299`.

## Watch test

`clang/test/Contracts/OpenBugs/underscore-keywords-without-p4299.cpp`
(XFAIL), mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-underscore-keywords-without-p4299.C`.
