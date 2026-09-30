# CLANG-617: the bytecode constant interpreter does not report contract problems as M7-M9 require

**Status:** Open.
**Kind:** defect.
**Affects:** measured 2026-09-30 on the branch install at `58e651a5964d`, with
`-fexperimental-new-constant-interpreter`.  The tree evaluator (the default)
is correct since CLANG-611/614.
**Watch test:** `clang/test/Contracts/OpenBugs/bytecode-constexpr-contract-problems.cpp`.

## What is wrong

DECISIONS.md M7-M9 (notadragon `src/pubs/impl/p3850impl/DECISIONS.md`,
section P) say how contract problems met while constant-evaluating are
reported: a not-constant predicate is diagnosed (error under a terminating
semantic, warning under observe) only if the evaluation otherwise completes;
if the evaluation outside the predicates is not constant, every contract
diagnostic is discarded; every problem is reported at its own location; and
an array bound is judged like a `const size_t` initializer.

The bytecode interpreter (`clang/lib/AST/ByteCode/`, contract support in
`Compiler::visitContractStmt` and `ContractFailed`) has its own contract
implementation, which the CLANG-611/614 rework of `ExprConstant.cpp` did not
touch.  Under it:

- a not-constant predicate makes the evaluation fail instead of being
  reported once the evaluation completes, so `static_assert (h (g) == 1)`
  with a precondition reading a non-constant `g` is rejected under observe;
- only the first problem of an evaluation is reported;
- an observe warning can be issued more than once for one expression.

## Measurement

The `notional` group of the contract test matrix (466 cells), probed with
`CONTRACT_MATRIX_CLANG_FLAGS=-fexperimental-new-constant-interpreter`
(`contract-matrix-gen.py probe --group notional`): 216 cells mismatch, all
syntax-phase, all Clang; the same probe with the tree evaluator mismatches in
2 cells (a repeated warning, fixed at the same time as this was filed).

| mismatch | cells |
|---|---|
| error missing | 100 |
| error unexpected, warning missing (a not-constant predicate under observe) | 61 |
| warning missing | 22 |
| error unexpected | 14 |
| warning unexpected | 12 |
| warning repeated | 7 |

The watch test runs the tree evaluator's three M7-M9 regression tests
(`constexpr-contract-every-problem.cpp`, `constexpr-contract-array-bound.cpp`,
`constexpr-contract-observe-warning-once.cpp`) under the interpreter; all
three fail today.
