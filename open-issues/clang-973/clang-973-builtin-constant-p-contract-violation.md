# CLANG-973: `__builtin_constant_p` of a call with a contract violation is true in a constant context

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-06, the Space's Release build of
`contracts-p3850-working` `5b48544b769c`
**Watch test:** `clang/test/Contracts/OpenBugs/constexpr-builtin-constant-p-contract-violation.cpp`
**Found by:** M2-Clang-j (check against GCC and EDG, which evaluate the
operand speculatively and yield false)
**Band:** `1090-p2900-base-sema-constexpr` (`EvaluateBuiltinConstantP`;
the interpreter's `BCP` opcode and `EvalEmitter::speculate`)

## Symptom

```
constexpr int f(int x) pre(x > 0) { return x; }
static_assert(!__builtin_constant_p(f(0)));   // fails: the builtin is 1
```

Under `-fcontract-evaluation-semantic=enforce` and `=observe`, with both
constant evaluators, and for a failing precondition, `contract_assert` in
the body, or postcondition.  No contract violation is reported (correct),
but the builtin yields true.  In a constant context a contract violation is
recorded and the evaluation continues, so the operand evaluates to a value;
the speculation then drops the recorded violation and nothing is left to
make the operand not a constant.  Outside a constant context the violation
already makes the fold fail, and the builtin is false there.

## Expected

The builtin is false, with nothing reported: its operand is evaluated
speculatively, and a contract violation in it makes it not a constant, as
GCC and EDG do.  Under `ignore` nothing is checked and the call is a
constant (true).
