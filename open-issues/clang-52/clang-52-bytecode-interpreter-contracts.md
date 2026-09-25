# CLANG-52: The bytecode constant interpreter does not support contracts

**Kind:** defect (bogus rejection, missing diagnostic)
**Status:** Open -- found 2026-09-25 (review round #12, F1-clang10ae#e37)
**Affects:** `-fexperimental-new-constant-interpreter` with any contract
assertion in a function evaluated at compile time
**Workaround:** use the default constant evaluator
**GCC:** no counterpart (one constant evaluator)

## Symptom

[`bytecode-interpreter-contracts.cpp`](bytecode-interpreter-contracts.cpp),
under `-fexperimental-new-constant-interpreter`:

- `constexpr int f(int x) { contract_assert(x > 1); return x; }` --
  `constexpr int c = f(5);` is rejected: "constexpr variable 'c' must be
  initialized by a constant expression", with no further note.
- A violated precondition or postcondition (`pre(x > 10)`, `post(r : r > 10)`,
  called with 5) is silently accepted.

The default evaluator accepts the first and diagnoses both of the others with
"contract failed during execution of constexpr function".

## Cause

`Compiler<Emitter>::visitStmt` (`clang/lib/AST/ByteCode/Compiler.cpp`) has no
`ContractStmt` case, so a `contract_assert` is unsupported, and
`Compiler<Emitter>::visitFunc` never emits the function's pre/postconditions
(nor binds a ResultNameDecl).  `grep -rn Contract clang/lib/AST/ByteCode/`
finds only `State.h`.

## Watch test

Two files, one per shape:
`clang/test/Contracts/OpenBugs/bytecode-contract-assert.cpp` and
`clang/test/Contracts/OpenBugs/bytecode-pre-post-violation.cpp` (both XFAIL;
both pass under the default evaluator).  No GCC mirror.
