# CLANG-507: A labelled contract after a trailing return type ending in `&` / `*` is rejected

**Kind:** defect (rejects valid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-13)
**Affects:** `-fcontracts-p3400`; `pre<label>(...)` / `post<label>(...)`
directly after a trailing return type whose last token is a ptr-operator
(`-> int&`, `-> int*`, `-> const int&`)
**Workaround:** name the return type through an alias (`using R = int&;` then
`-> R pre<obs>(...)`), or use a leading return type
**GCC:** has the same defect (GCC-505 in that fork)

## Symptom

[`trailing-return-ptr-operator-label.cpp`](trailing-return-ptr-operator-label.cpp):

```
CASE=1  auto f(int x) -> int& pre<obs>(x > 0) { ... }
        error: expected function body after function declarator
CASE=2  auto h(int x) -> int* pre<obs>(x > 0) { ... }   (same)
CASE=3  struct S { auto m(int x) -> const int& pre<obs>(x > 0) { ... } };
        error: expected ';' at end of declaration list
CASE=4  `-> int pre<obs>(...)` and `-> int& pre(x > 0)`: accepted
```

## Cause

`Parser::ParseTypeName` (`clang/lib/Parse/ParseDecl.cpp`) skips
`ParseDeclarator` for a trailing return type only when a contract keyword
follows the type-specifiers directly (`isFunctionContractKeyword(Tok)` right
after `ParseSpecifierQualifierList`).  After a ptr-operator the abstract
declarator is parsed (`ParseDeclaratorInternal` / `ParseDirectDeclarator`),
and it takes `pre<obs>` for a template-id.  The guard mirrors GCC's, which has
the same hole.

Fix direction: stop the abstract declarator at a contract keyword in
`DeclaratorContext::TrailingReturn(Var)` wherever it occurs (after each
ptr-operator), not only at its start.

## Watch test

`clang/test/Contracts/OpenBugs/trailing-return-ptr-operator-label.cpp`
(XFAIL), mirrored in the GCC fork by
`g++.dg/contracts/cpp26/open-bug-trailing-return-ptr-operator-label.C`
(`dg-xfail-if`).
