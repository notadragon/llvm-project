# CLANG-558: C -- a handler with a `const volatile contract_violation_t *` parameter is accepted

**Kind:** defect (accepts invalid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-d-13)
**Affects:** C (D4299) replacement violation handlers
**Workaround:** n/a (write the documented signature)
**GCC:** has the same defect (GCC-564 in that fork)

## Symptom

D4299 requires `void handle_contract_violation(const contract_violation_t
*)`, and a non-const pointee is already diagnosed ("must have signature").
[`c-violation-handler-cv-param.c`](c-violation-handler-cv-param.c) declares
the parameter as `const volatile contract_violation_t *`: it is accepted,
installed as the handler, and prints `user handler` under
`-fcontract-evaluation-semantic=observe`.  This is the C shape of CLANG-24
(the C++ handler's `const volatile` reference).

## Cause

`CodeGenModule::EmitGlobalFunctionDefinition`
(`clang/lib/CodeGen/CodeGenModule.cpp`, the D4299
`__handle_contract_violation` alias block) checks the pointee with
`isConstQualified()` only, so any extra qualifier passes.

Fix direction: require the pointee's qualifiers to be exactly `const`
(`Pointee.getQualifiers() == Qualifiers::fromCVRMask(Qualifiers::Const)`);
ideally move the check into Sema with the C++ handler check.

## Watch test

`clang/test/Contracts/OpenBugs/c-violation-handler-cv-param.c` (XFAIL),
mirrored in the GCC fork by
`gcc.dg/contracts/open-bug-c-violation-handler-cv-param.c`, which fails the
same way (missing diagnostic, `xfail`).
