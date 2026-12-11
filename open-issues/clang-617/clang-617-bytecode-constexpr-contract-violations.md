# CLANG-617: the bytecode constant interpreter does not report contract violations as M7-M9 require

**Status:** Open, for later papers only.  Deferred by the user 2026-09-30;
un-deferred 2026-12-01 (notadragon_wg21 DECISIONS.md E228.8); scoped by E252
(a), 2026-12-02: every P2900 divergence closed for stack PR S4 (done in
M2h-Clang); P3097's before S8 (done in M6a-Clang); P3100's and P4405's with
their papers.  What remains: P4405, P3100, core-language UB the interpreter
handles differently (not contracts), and the upstream CLANG-962 aborts.
**Kind:** defect.
**Affects:** measured 2026-09-30 on the branch install at `58e651a5964d`, with
`-fexperimental-new-constant-interpreter`.  The tree evaluator (the default)
is correct since CLANG-611/614.
**Run:** `bin/clang/test.sh --bytecode` (notadragon_wg21), the lit parameter
`contracts-bytecode` of `clang/test/Contracts/lit.local.cfg`.

## State after M2d-Clang (2026-12-01)

Fixed: the interpreter records contract violations in `State::ContractViolations`
and its entry points report them through the tree evaluator's
`ContractViolationReport` (`InterpContractReport`, ExprConstant.cpp), so
M7-M9, E225 (narrowing) and E226 hold for both; a predicate runs as a
speculation (`ContractPredicate` opcode) that recovers from a not-constant
predicate; `PredicateRollback` (InterpState) undoes what a predicate
modifies, revives what it frees and discards what it leaks (E8, E232);
constructors, destructors and union assignments check their contracts;
the result name is not a const object.  The M7-M9 tests and
`contract-constexpr-side-effect-rollback.cpp` run under the interpreter in
`bytecode-constexpr-contract-reporting.cpp`.  The whole directory under the
interpreter: 126 failures before, 76 after.

## State after M2h-Clang (2026-12-02)

Fixed for P2900 (E252): a const local whose initializer met a contract
violation under observe warned again each time a later evaluation read it,
because the interpreter evaluates the initializer again inline after
`VarDecl::evaluateValue()` has already reported it (`Compiler::visitDeclRef`
now drops the violations that re-evaluation records); and
`Context::isPotentialConstantExpr` checks on their own the postconditions
the body does not reach, as the tree evaluator does
(`Compiler::visitPostconditionsAlone`; one naming `this` is skipped, there
being no object).  `bytecode-constexpr-contract-reporting.cpp` runs
`constexpr-contract-observe-not-constant-init.cpp`,
`matrix-notional-observe-warnings.cpp` and
`p2900-constexpr-potential-postcondition.cpp` under the interpreter.  The
whole directory under the interpreter: 76 failures before, 71 after.

## State after M6a-Clang (2026-12-03)

Fixed for P3097 (E252): a virtual call whose final overrider is another
function now checks the interface contracts under the interpreter too.
`CallVirt` calls the named function's interface wrapper
(`Program::getOrCreateInterfaceWrapper`), whose byte code
(`Compiler::visitInterfaceWrapper`) checks its preconditions, forwards the
arguments to the dispatching virtual call and checks its postconditions.
`p3097-bytecode-interface-contracts.cpp` runs forwarding shapes and
`constexpr-virtual-interface-contracts.cpp` / `p3097-enforce-constexpr.cpp`
under both evaluators.  The P3097 row of the table below is closed.  The
whole directory under the interpreter (measured at the M6a head): 71
failures before, 68 after, none P3097 (the three passing `OpenBugs/` watch
tests below are unchanged).

## State after M6d-Clang (2026-12-04)

The whole directory under the interpreter: 70 failures + the same three
XPASS watch tests.  M6b's new tests add two, both upstream defects
(`function-contract-evaluation.cpp`, CLANG-962;
`constexpr-structor-lambda-contracts.cpp`, CLANG-970; rows below), and
CLANG-971's fix (M6d) adds none.

Left, triaged (run 2026-12-02 at the M2h head); none is P2900:

| cause | scope | tests |
|---|---|---|
| the in-call analysis fold (`evaluateInContractCall`) gives every parameter an unknown value under the interpreter, so it proves less | P4405 | 27: the `p4405-*` analysis/fold/prove/nested/unreachable tests and `Runnable/p4405-fold-not-evaluated.cpp` |
| ~~the interface contracts of a virtual call are not evaluated~~ (fixed in M6a-Clang) | P3097 | 3: `constexpr-virtual-interface-contracts.cpp`, `p3097-enforce-constexpr.cpp`, `p4451-callerside-virtual-constexpr.cpp` |
| fold checks (CLANG-753 shapes) | P3100 | 6: `p3100-null-unaccessed-indirection-codegen.cpp`, `Runnable/p3100-null-unaccessed-indirection-fold.cpp`, `p3100-mptr-null-{data,fn}-constexpr.cpp`, `p3100-pure-virtual-direct-constexpr.cpp`, `p3100-remainder-overflow-comment.cpp` |
| core-language undefined behaviour the interpreter accepts or diagnoses differently; no `-fcontracts` in any of them (upstream interpreter, or this branch's CLANG-1 fix, which is tree-evaluator only) | other, not contracts | 13: `constexpr-double-destroy`, `-dynamic-cast-past-end-downcast`, `-dynamic-cast-typeid-outside-lifetime`, `-heap-after-dtor`, `-modify-new-const`, `-null-data-member-pointer-address`, `-null-indirection-no-read`, `-object-lifetime`, `-ptrmem-cast-unrelated-base`, `-ptrmem-object-lacks-member`, `-pure-virtual-direct-call`, `-vbase-conversion-destroyed-named`, `-virtual-call-base-mem-init` |
| the program aborts at run time (exit -6) through upstream CLANG-962 (`bug-reports/`), not ours | other, upstream | 23: the Runnable P3099/P3400/P3290 message tests, `p3097-capture-message.cpp`, `lambda-test.cpp`, `contract-result-binding-mutation.cpp`, `function-contract-evaluation.cpp` (M6b; CLANG-962's external-linkage form), and `p3400-label-{late-parsed,prvalue-template,stateful-facet}.cpp` (same signature) |
| a destructor does not end a base subobject's lifetime, upstream CLANG-970 (`bug-reports/`), not ours | other, upstream | 1: `constexpr-structor-lambda-contracts.cpp` (M6b), whose `-DBASE` RUN lines are meant for the tree evaluator only and `--bytecode` adds the interpreter to them |

Three `OpenBugs/` watch tests pass under the interpreter
(`constexpr-dynamic-cast-vbase-construction.cpp`,
`constexpr-empty-copy-past-end.cpp`,
`p3098-union-defaulted-assign-capture-constexpr.cpp`): their bugs are the
tree evaluator's.

## What is wrong

DECISIONS.md M7-M9 (notadragon `src/projects/p3850impl/DECISIONS.md`,
section P) say how contract violations met while constant-evaluating are
reported: a not-constant predicate is diagnosed (error under a terminating
semantic, warning under observe) only if the evaluation otherwise completes;
if the evaluation outside the predicates is not constant, every contract
diagnostic is discarded; every violation is reported at its own location; and
an array bound is judged like a `const size_t` initializer.

The bytecode interpreter (`clang/lib/AST/ByteCode/`, contract support in
`Compiler::visitContractStmt` and `ContractFailed`) has its own contract
implementation, which the CLANG-611/614 rework of `ExprConstant.cpp` did not
touch.  Under it:

- a not-constant predicate makes the evaluation fail instead of being
  reported once the evaluation completes, so `static_assert (h (g) == 1)`
  with a precondition reading a non-constant `g` is rejected under observe;
- only the first violation of an evaluation is reported;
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
(`constexpr-contract-every-violation.cpp`, `constexpr-contract-array-bound.cpp`,
`constexpr-contract-observe-warning-once.cpp`) under the interpreter; all
three fail today.

## A non-manifest fold reports under observe (CLANG-920's shapes)

The tree evaluator reports contract violations only from a manifestly
constant evaluation: each `ContractViolationReport` in `ExprConstant.cpp` is
told whether its entry point is manifest, and a generic fold
(`isEvaluatable`, `EvaluateAsRValue`, `EvaluateAsInt`, ...) asked to run
"in a constant context" only fails on a recorded violation (CLANG-920, fixed
2026-11-25).  The interpreter's `ContractFailed` still reports from such a
fold.  With `constexpr int f(int x) pre(x > 0)` and `constexpr int k() {
return f(0); }`, under observe with code generation, `return f(0);`,
`return f(0) + 1;` and `return k();` in ordinary functions draw "contract
failed during execution of constexpr function" (4 warnings for those three
plus an emitted `k`; 0 with `-fsyntax-only`; measured 2026-11-25 on the
install built from `8408bf6fe1fb`).  The fix there is the same distinction:
`EvalSettings` would need to say whether the evaluation is manifest, and
`ContractFailed` report only if it is.  `non-mce-false-precondition.cpp`
and `constexpr-contract-manifest-codegen.cpp` pin the tree evaluator's
behaviour; they belong in the lit switch the plan below describes.

## The narrowing check treats a contract violation as non-constant (E225)

Under E225 a braced initializer's source whose only non-constant part is a
contract predicate is a constant for the narrowing check, and the contract
violation is reported once (`Expr::EvaluateNarrowingSourceWithContracts`,
tree evaluator only).  With the interpreter that entry point does nothing,
so every such source is a variable: `char x{f(5)};` with a false
precondition is "non-constant-expression cannot be narrowed" under every
semantic, and a constexpr variable's or template argument's narrowing is
both a narrowing error and its own report, which under observe can repeat
(measured 2026-11-25 on the install built for N1-Clang).  The fix is the
interpreter's own evaluation in a constant context that records violations
and keeps the value.  `braced-init-narrowing-contract.cpp` pins the tree
evaluator.

## Other Contracts tests failing under the interpreter

Measured 2026-09-30 at `e551cc96e842` by running each Contracts test's plain
`%clang_cc1 ... -verify` RUN lines (239 of the 883 files have one that passes
today) with and without `-fexperimental-new-constant-interpreter`.  25 fail
under the interpreter only:

- M7-M9 reporting (this issue proper): `constexpr-contract-array-bound`,
  `constexpr-contract-every-violation`, `constexpr-contract-observe-not-constant-init`,
  `constexpr-contract-observe-warning-once`, `constexpr-observe-nonconstant-predicate`,
  and seven `matrix-notional-*` files (enforce/observe/quick-enforce errors,
  their not-constant variants, observe warnings).
- Contracts on constexpr constructors, destructors and virtual interfaces:
  `constexpr-ctor-contracts`, `constexpr-dtor-contracts`,
  `constexpr-virtual-interface-contracts`.
- Not yet diagnosed (some may be upstream interpreter differences, not ours):
  `Sema/expr.const.cpp`, `coroutine-compat`, `lambda-capture-scope-diagnostics`,
  `p3400-control-scope`, `parse-contract-grammar`, `postcondition-param-lambda`,
  `result-name-shadows-lambda-capture`, `noncopyable-capture-on-declaration`,
  `contract-control-using-qualified-in-label`, `constexpr-double-destroy`.

The other 644 files (driver, FileCheck and runnable RUN lines) were not
measured; the first step below covers them.

## A fold drops the P3100 null-indirection checks (CLANG-753)

Measured 2026-10-14 on the branch install at `77a97b5653f3` (M65-Clang).
The tree evaluator gives up on an indirection through a null pointer in an
evaluation that is not manifestly constant-evaluated
(`refuseP3100NullIndirection`, `ExprConstant.cpp`), so CodeGen does not fold
a constexpr call whose run-time `ub:expr.unary.dereference.nullptr` check
would fail.  The interpreter has no counterpart:
`Runnable/p3100-null-unaccessed-indirection-fold.cpp` built with
`-fexperimental-new-constant-interpreter` folds the `if` condition of 13 of
its 15 forms (`sp->sf()`, `(*sp).sf()`, `sp->ck`, `sp->E`, `&sp->k`,
`&p[0]`, `*p;`, `&*fp`, `*fp;`, `&sp->m`, `&sp->arr[1]`, `&pp[0][1]`,
`F &r = *fp`; not `&*p` or `int &r = *p`), so those checks never run, and
`__builtin_constant_p` of such a call is 1.

## Plan (when this is picked up)

The goal is that every Contracts test runs under both evaluators without
duplicating any test by hand, so a gap shows up as soon as it is introduced.

The switch already exists: `-f[no-]experimental-new-constant-interpreter`,
whose default is the CMake option `CLANG_USE_EXPERIMENTAL_CONST_INTERP`
(off).  Upstream's own approach, two RUN lines per file with
`-verify=ref,both` / `-verify=expected,both` prefixes where diagnostics
differ (about 490 upstream test files), is the manual duplication to avoid.
A second build with the CMake option on would run all of clang/test through
the interpreter but costs a second 2.5-hour tree; not worth it.

1. Add `clang/test/Contracts/lit.local.cfg` (about 20 lines): when a lit
   parameter is set, append `-fexperimental-new-constant-interpreter` to the
   `%clang_cc1`, `%clang` and `%clangxx` substitutions for the directory and
   add a lit feature (`contracts-bytecode`).  Add a `--contracts-bytecode`
   option to notadragon `bin/clang/test.sh`.  The directory runs in about 15
   seconds of lit time, so the second run is nearly free.
2. Run the whole Contracts suite both ways on the Space to get the complete
   failure list, including the files the measurement above could not run.
3. Triage each failure: ours (fix it) or an upstream interpreter limitation
   (`UNSUPPORTED: contracts-bytecode` with a comment, or `ref`/`expected`
   verify prefixes where only the diagnostics differ).  Record each in the
   ledger.
4. Fix this issue: port the tree evaluator's M7-M9 reporting (ExprConstant.cpp
   `ContractViolationReport`: report once the evaluation completes, every
   violation at its own assertion, observe warnings deduplicated per expression)
   into the interpreter's contract code (`Compiler::visitContractStmt`,
   `ContractFailed`).  When the watch test XPASSes, retire it.
5. Make the both-ways run part of the normal Contracts gate.

The switch alone is about an hour; the cost is in steps 3 and 4.
