# CLANG-652: an empty diagnostic message matches no message across redeclarations

**Status:** Open.
**Kind:** defect.
**Affects:** measured 2026-10-07 on the branch install at `97f9f8f51b4e`.
Found writing the CLANG-651 mirror of GCC's `p3099-message-redecl-empty.C`.
**Watch test:** none separate; `clang/test/Contracts/p3099-message-redecl-empty.cpp`
lands with the fix.

## What is wrong

`void f(int x) pre(x > 0, ""); void f(int x) pre(x > 0);` is accepted, in
either order, and so is a message object whose text is empty against no
message.  P3099R3's wording requires both contracts to "specify a
diagnostic-message with the same text or neither do", and its "Empty string
vs. no string" section keeps the two distinct (`message()` is `""` for one
and null for the other).  GCC diagnoses all three.

## Cause

The redeclaration comparison in `SemaContract.cpp` compares
`ContractStmt::getUserMessage` text only, and that returns an empty string
both for no message and for an empty one.

## Fix

Compare whether each side has a message (a syntactic message or
`[[clang::contract_message]]`) before comparing the text.
