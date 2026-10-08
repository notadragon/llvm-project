# CLANG-654: a variadic C handle_contract_violation is accepted as the handler

**Status:** Open.
**Kind:** defect.
**Affects:** measured 2026-10-07 on the branch install at `97f9f8f51b4e`,
C with `-fcontracts-p4299`.  Found writing the CLANG-651 mirror of GCC's
`contracts-handler-sig-variadic.c`.
**Watch test:** none separate; `clang/test/Contracts/C/contracts-handler-sig-variadic.c`
lands with the fix.

## What is wrong

`void handle_contract_violation(const contract_violation_t *cv, ...)` is
not diagnosed, and the `__handle_contract_violation` alias is emitted for
it.  D4299R0 requires the replacement to return `void` and take a single
parameter of type `const contract_violation_t *`; GCC diagnoses it.

## Cause

The signature check in `CodeGenModule.cpp` tests the return type, the
parameter count and the parameter's type, but not whether the function is
variadic.

## Fix

Require `!FD->isVariadic()` too.
