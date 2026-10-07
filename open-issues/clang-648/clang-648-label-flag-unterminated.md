# CLANG-648: a malformed assertion-control label without -fcontracts-p3400 is not reported as needing the flag

**Status:** Open.
**Kind:** defect.
**Affects:** measured 2026-10-07 on the branch install at `e1bb6ee6dc5e`,
without `-fcontracts-p3400`.  Found writing the CLANG-647 mirror of GCC's
`label-recovery-unterminated.C` (GCC-665).
**Watch test:** none separate; `clang/test/Contracts/label-recovery-unterminated.cpp`
lands with the fix.

## What is wrong

Without `-fcontracts-p3400`, `pre<l>(x > 0)` is reported as
"assertion-control labels require '-fcontracts-p3400'".  A label that is
also malformed is not: `void j(int x) pre<1 x;` reports only
"expected '>'", at namespace scope and in a class alike.  GCC reports both.
Recovery is right (the declarations after it are still diagnosed).

## Cause

`Parser::ParseContractAfterKeyword` diagnosed the missing flag only after
parsing the label's expression and its `>`, and returned on the missing
`>` first.  For a contract cached to be parsed later (a member function's),
`LateParseFunctionContractSpecifier` caches the label and fails on the
missing `>` before the re-parse that would diagnose the flag ever runs.

## Fix

Diagnose the flag on the `<`, before the label's contents, on both paths;
the cached path then drops the label's tokens so the re-parse does not
report it again.
