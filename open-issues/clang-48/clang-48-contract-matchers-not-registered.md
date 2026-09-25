# CLANG-48: Contract AST matchers are not registered in the dynamic matcher registry

**Kind:** defect (missing tooling support)
**Status:** Open -- found 2026-09-25 (review round #12, F1-clang10ae#e7)
**Affects:** clang-query and every other `ast_matchers::dynamic` client: the
contract matchers cannot be named from a string
**Workaround:** use the matchers from C++ (they exist in `ASTMatchers.h`)
**GCC:** no counterpart

## Symptom

`ASTMatchers.h` declares `contractStmt`, `contractSpecifierDecl`,
`resultNameDecl`, `hasContractSpecifier`, `hasAnyContract`, `hasResultName`,
`forEachContract`, `isPrecondition`, `isPostcondition`, `isContractAssert` and
`hasFunctionContracts`, but none is registered, so e.g.
`clang-query -c "match contractStmt()"` would fail with an unknown-matcher
error.  Measured statically only: `grep -ci contract
clang/lib/ASTMatchers/Dynamic/Registry.cpp` = 0.  clang-query is not part of
our build (clang-tools-extra is not enabled), so the runtime error could not
be observed.  Distinct from CLANG-18 (the generated reference HTML).

## Cause

`RegistryMaps::RegistryMaps` (`clang/lib/ASTMatchers/Dynamic/Registry.cpp`)
has no `REGISTER_MATCHER` line for any of the eleven.

## Watch test

None written.  The Clang lit suite has no way to reach the dynamic registry:
the options are a `clang/unittests/ASTMatchers/Dynamic/RegistryTest.cpp`
gtest, or a clang-query lit test in `clang-tools-extra/test/clang-query/`,
which our build does not include and which therefore could not be dry-run.
No GCC mirror.
