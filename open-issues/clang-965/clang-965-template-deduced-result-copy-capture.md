# CLANG-965: copy-capturing the result name of a deduced-return function template crashes

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, `contracts-p3850-working` with M2e-Clang's fixes
(release build with assertions, in the Space)
**Watch test:** `clang/test/Contracts/OpenBugs/result-name-copy-capture-deduced-template.cpp`
**Found by:** M2e-Clang, fixing CLANG-921 (the template half of its watch test)
**Stack PR:** S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
template <class T> auto h(T t) post(r : [r] { return r > 0; }()) { return t; }
int use() { return h(1); }
```

Asserts in `ASTContext::getTypeInfoImpl` ("cannot request the size of an
undeduced or dependent auto type"), from `CheckArgAlignment` of the
lambda's call, while `InstantiateContractSpecifier` substitutes the
specialization's contracts from `InstantiateFunctionDefinition` (reached
from `DeduceReturnType`).  `[&]` works, and so does the non-template case
since CLANG-921 (a lambda in a predicate naming a result name of
placeholder type is dependent until the rebuild).  Marking the
instantiated lambda dependent at closure creation in
`TreeTransform::TransformLambdaExpr` when the specialization's return type
is undeduced did not take effect; not investigated further.

## Expected

Accepted (DECISIONS.md E231, as for CLANG-921): the postcondition is rebuilt
once the specialization's return type is deduced.
