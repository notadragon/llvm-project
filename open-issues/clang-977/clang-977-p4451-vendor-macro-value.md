# CLANG-977: `__clang_contracts_p4451` was refreshed to 202612L; it must stay 202611L

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-10, by reading `contracts-p3850-working` `8d432b4f4fca`
(found by the GCC refresh F-GCC, comparing against Clang's)
**Watch test:** none yet; the fix should add a test that pins the value
**Band:** `1500-p4451` (`clang/lib/Frontend/InitPreprocessor.cpp`)

## Symptom

The 2026-12-09 refresh of the unadopted feature-test macros
(`6b96062b3646`) also moved the P4451 vendor macro:

```
-    Builder.defineMacro("__clang_contracts_p4451", "202611L");
+    Builder.defineMacro("__clang_contracts_p4451", "202612L");
```

## Expected

`202611L`.  P4451R2 is adopted, so its values are fixed by the paper, and
the refresh leaves them alone (notadragon_wg21
`src/projects/p3850impl/private-ftm-dates.md`).  GCC's
`__gcc_contracts_p4451` (F-GCC, `f50d3197435`) and EDG's vendor macro
(F-EDG, `7b259887ef`) both stay `202611L`, so Clang is now the odd one out.

## Fix

Change the value back to `202611L` and add a test that pins it (no current
test checks the value; the `contract-options-additive-*` tests only use
`#ifdef`).  That changes a line claimed by `1500-p4451`, so regenerate.
The S7 stack level contains the line, so rebuild it before the stack is
posted.
