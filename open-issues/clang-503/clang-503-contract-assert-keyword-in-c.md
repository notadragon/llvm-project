# CLANG-503: `contract_assert` is a keyword in C, and in C / C++98 the statement fails an assertion

**Kind:** defect (rejects valid; assertion failure in the parser)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-7)
**Affects:** C with `-fcontracts-p4299` (any `-std=`); C++98/03 with
`-fcontracts`
**Workaround:** in C, use `_ContractAssert` or `<stdcontracts.h>` and do not
name anything `contract_assert`; none for the C++98 crash other than not
writing `contract_assert`
**GCC:** correct (`contract_assert` is an ordinary identifier in C and in
C++98)

## Symptom

[`contract-assert-keyword-in-c.c`](contract-assert-keyword-in-c.c) declares
and calls an ordinary function named `contract_assert`:

```
clang -std=c23 -fcontracts-p4299:
  error: expected identifier or '('                          (the declaration)
  Assertion `isAnyContractKeyword(Tok) && "Not a contract keyword?"' failed
    in Parser::ParseFunctionContractSpecifierImpl, from
    Parser::ParseContractAssertStatement                     (the call)
clang++ -std=c++98 -fcontracts:   the same assertion on the call
gcc / g++ -std=c++98:             clean
```

D4299 spells the C keyword `_ContractAssert`; `contract_assert` exists in C
only as a macro in `<stdcontracts.h>`.

## Cause

- `KEYCONTRACTS` in `getKeywordStatus` (`clang/lib/Basic/IdentifierTable.cpp`)
  enables `contract_assert` (`CONTRACTS_KEYWORD` in `TokenKinds.def`) for
  `LangOpts.ContractsP4299` as well as `LangOpts.Contracts`, so it is a
  keyword in C.
- `ParseStatementOrDeclarationAfterAttributes` (`ParseStmt.cpp`) dispatches
  `kw_contract_assert` to `ParseContractAssertStatement`, which calls
  `ParseFunctionContractSpecifierImpl`; that asserts
  `isAnyContractKeyword(Tok)`, but `Parser::getContractKeyword`
  (`ParseContracts.cpp`) returns `std::nullopt` for everything but the C
  underscore keywords when `!getLangOpts().CPlusPlus11` -- before its
  `kw_contract_assert` test.  In C that is every `-std`; in C++ it is C++98/03.

Fix direction: make `contract_assert` a C++-only keyword (keep the C
underscore spellings on `ContractsP4299`), and in `getContractKeyword` map
`kw_contract_assert` before the C++11 test (or diagnose contracts below
C++11).

## Watch test

`clang/test/Contracts/OpenBugs/c-contract-assert-identifier.c` and
`clang/test/Contracts/OpenBugs/contract-assert-cxx98.cpp` (both XFAIL),
mirrored in the GCC fork by the expected passes
`gcc.dg/contracts/open-bug-c-contract-assert-identifier.c` and
`g++.dg/contracts/cpp26/open-bug-contract-assert-cxx98.C`.
