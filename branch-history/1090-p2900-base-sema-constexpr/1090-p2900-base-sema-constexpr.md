---
id: 1090-p2900-base-sema-constexpr
subject: '[clang][contracts][P2900] evaluate contracts during constant evaluation'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
Evaluating a contract during constant evaluation.

`EvaluateContract` is the whole of it in one function: resolve the
contract's constant-evaluation semantic, evaluate the predicate, and on
failure either warn and continue (`observe`) or diagnose and stop
(`enforce`).  Around it sit the three places the evaluator has to call it
from -- `EvaluatePreContracts` and `EvaluatePostContracts` bracketing
`HandleFunctionCall`, and a `Stmt::ContractStmtClass` case in
`EvaluateStmt` for a `contract_assert` in a statement position.

**`-fcontract-evaluation-semantic=` arrives here**, the first commit whose
behaviour depends on the semantic: `ignore`, `observe`, `enforce` or
`quick_enforce`, the translation unit's evaluation semantic, stored in
`ContractOptions::DefaultSemantic` and read only by the resolver, which
stores each assertion's semantic on it.

**The default is `enforce`.**  The evaluation semantic is
implementation-defined, and the draft's recommended practice
([basic.contract.eval]) is "By default, evaluations of contract assertions
should use the enforce semantic."  It is also GCC's default, so a program
with contracts means the same under either compiler without a flag, and it
is the one semantic that both reports a violation (calling the
replaceable violation handler, so that a program can log it) and stops the
program.  `quick_enforce` -- terminate at once, with no handler and no
runtime -- was raised in review as a cheaper default; it trades the
handler away, which is the opposite of what a first-time user of contracts
expects from a failed check, and it remains one flag away for code that
wants it.  `observe` and `ignore` would make a contract violation silent or
non-fatal by default, which the recommended practice argues against.

The driver forwards the flag with `-fcontracts`; the round trip is the
marshalling's, except for an AST input (`GenerateLangArgs`'s early return
and `ParseLangArgs`'s AST-input path), which keeps the semantic of the
compilation that evaluates its assertions rather than the AST file's: the
semantic is not part of a module file or a precompiled header, and the
importer's own semantic applies (`module-pcm-codegen-semantic.cpp`,
`module-importer-semantic-constexpr.cpp`).  Each later paper's semantics
are a line of their own in the value lists.

Three things worth a reviewer's attention:

**Observe must leave the expression constant.**  A failed `observe` emits
`warn_constexpr_contract_failure` through `Info.report` and returns
success, because [basic.contract.eval] does not make an observed violation
ill-formed.  A failed `enforce` goes through `CCEDiag`, which is what makes
the expression non-constant.  Getting that pair the wrong way round turns
either a diagnostic into a hard error or a hard error into silence, and
`contract-constexpr-multi-observe.cpp` and
`contract-constexpr-observe-cap.cpp` pin both the behaviour and the cap on
how many observes one evaluation reports.

**What a predicate modifies is undone.**  `[basic.contract.eval]` permits
an evaluation that produces a predicate's value without its side effects,
so `EvaluateContract` evaluates the predicate for real and then undoes
everything it modified (`PredicateRollback`): the enclosing evaluation
proceeds as if the predicate had not been evaluated and means the same
under every evaluation semantic.  `findSubobject`, which every modifying
access goes through, saves the complete object the first time; restoring
happens in place, because the enclosing evaluation may be initializing a
subobject of it; locals and temporaries the predicate created are left
alone (`createLocal` reports them), and a heap allocation it deallocates
is revived.  `contract-constexpr-side-effect-rollback.cpp` has the shapes.
A predicate that exits via an exception is one that is not a core
constant expression, and so a violation too
(`contract-constexpr-throwing-predicate*.cpp`).

**Reading a result name needs a hole in `findCompleteObject`.**  A
postcondition names the return value of a call that, at constant-evaluation
time, has no object to point at -- so `ContractResultBindingDecl` is resolved
against the call frame's temporary for it, and `EvalInfo` grows a `ResultSlot` /
`ResultValue` pair to carry it.  The `FIXME` there is honest: the
validation on that path is thinner than the rest.

`HandleFunctionCall` is shared with `4000-p3098`, which opens a capture
scope inside it.  The base sequencing here is the precondition call and the
contract-result return; P3098's capture binding and teardown sit between
them and are declared as cuts of the two segments concerned, so each
commit carries only its own lines.  The teardown was given a statement of
its own for exactly that reason -- written as
`return ContractsOK && CaptureScope.destroy();` the two features share a
line and no cut can divide them.

**A variable's constant destruction reports its contract violations too.**
`EvaluateDestruction` runs the destructor in an `EvalInfo` of its own, so
it has a `ContractViolationReport` of its own, keyed by the variable's
location: a `constexpr` variable or a class-type template argument, whose
destruction must be constant, reports them as any constant evaluation does;
for any other variable the destruction is evaluated only to learn whether
the object needs destroying at exit, so a violation just makes it
non-constant and the object is destroyed, and its destructor's assertions
evaluated, at run time.  `constexpr-dtor-contracts-constant-destruction.cpp`.

**Only a manifestly constant evaluation reports.**  `InConstantContext` is
not the test: upstream's generic folding entry points -- `isEvaluatable`,
`EvaluateAsRValue`, `EvaluateAsInt` and their kin -- are asked to fold "in a
constant context" by callers that only want to know whether an expression
folds; code generation calls `isEvaluatable` on every returned expression.
So each `ContractViolationReport` is told whether its entry point is
manifest: a constant expression, a constant initializer, a constant
destruction, an integral constant expression
(`EvaluateAsMandatedConstantRValue`, behind array bounds and the other
ICEs) and a static_assert message report; the generic folds do not, and
for them a recorded violation just makes the fold fail, so the expression is
evaluated, and its assertions checked, at run time.  Without that, under
observe, `return f(0);` in an ordinary function warned as if it were
constant-evaluated.  `constexpr-contract-manifest-codegen.cpp` checks each
manifest context reports once through code generation, and
`non-mce-false-precondition.cpp` that the folds report nothing.

**`__builtin_constant_p` speculates, and a contract violation makes its
operand not a constant.**  The operand is evaluated speculatively, so a
contract violation met there is not reported; in a constant context it is
recorded and the evaluation continues, so the speculation (the tree
evaluator's `EvaluateBuiltinConstantP`, the interpreter's `BCP` opcode and
`EvalEmitter::speculate`) sets the evaluation's earlier violations aside,
yields false if the operand recorded any, and drops them.  Under observe as
under enforce.  `constexpr-builtin-constant-p-contract-violation.cpp`.

**A contract never makes a braced initializer's source non-constant.**
The narrowing check ([dcl.init.list]) asks whether the source of a
conversion that can narrow is a constant, through `isCXX11ConstantExpr`,
outside a constant context, where a contract violation fails the evaluation;
the source would then be a variable and every such conversion a narrowing
error.  When that evaluation fails and contracts are enabled,
`getNarrowingKind` (for `DiagnoseNarrowingInInitList` only) evaluates the
source again through `EvaluateNarrowingSourceWithContracts`: in a constant
context, with a manifest `ContractViolationReport` whose `finishNarrowing`
reports the violations -- a warning under observe, errors under a terminating
semantic, which Sema emits -- and keeps the value, which decides whether the
conversion narrows.  It succeeds only if a contract violation was recorded, so
a source not constant for any other reason, and all code without contract
violations, take upstream's path unchanged; a conversion that cannot narrow
evaluates nothing.  A construct that is manifestly constant-evaluated itself
(a constexpr variable, a template argument, a constant-initialized local)
then evaluates the same call again; each violation carries the location of the
outermost call that reached it, and one the narrowing check reported is not
reported again by an evaluation whose expression contains that call, so a
member initializer or default argument still reports for each use.
`braced-init-narrowing-contract.cpp` and its run test.

**Nor a substitution, a constraint or an array bound.**  A
caller that needs the value whatever the assertions find -- a converted
constant expression in a SFINAE context, a constraint's atomic expression,
an array bound, an `enable_if` or `diagnose_if` condition -- sets
`EvalStatus::ContractViolationKeepsValue`.  Its `ContractViolationReport` then
reports a terminating violation as an error at once and the evaluation keeps
its value; otherwise the error would travel as a note of a failed
evaluation, which Sema's `SFINAETrap` turns into a silent substitution
failure and an array bound into a VLA, so the semantic would change the
overload selected.  The report goes through `ASTContext::ContractReportContext`,
which Sema implements (`SemaContract.cpp`): it emits outside any SFINAE
context (`Sema::EmitKeptValueContractDiagnostics`, also used for the
narrowing check's errors) and identifies the template substitution or
instantiation the evaluation runs in, which keys every report -- one
signature substituted again reports once, each specialization reports, and
a report where the template is defined covers them all.  A candidate that
overload resolution does not choose still reports: the substitution
evaluated it.  The converted-constant-expression path's own narrowing check
now evaluates with contracts too, so a contract-only template argument is
judged on its value under every semantic.  The class and its declarations
in `ASTContext.h`, `Expr.h` and `Sema.h` fall in 1020's and 1060's existing
segments; `Sema`'s constructor installs it.
`sfinae-contract-report.cpp` and its run test.

`ByteCode/State.h` gains the `EvaluateContracts` flag that lets an
evaluation give every contract assertion the ignore semantic, as
[expr.const] asks when judging whether a variable is constant-initialized.
It is set when the evaluation starts, from its `SemaProxy`
(`evaluateContracts`), which Sema answers from a RAII it holds around that
check (`Sema::IgnoreContractsInConstantEvaluationRAII`) -- no parameter is
threaded through `Expr`, `VarDecl` or `EvalInfo` (cor3ntin's review).  An
instantiation done during the evaluation evaluates its own contracts.

The bytecode interpreter (`-fexperimental-new-constant-interpreter`) must
agree with the tree evaluator on every case.  Contract violations are recorded in
`State`, shared by both; the interpreter's entry points hand theirs back
through `EvalSettings` and ExprConstant.cpp reports them with the same
`ContractViolationReport` (`InterpContractReport`).  In `ByteCode/Compiler.cpp`
a `ContractStmt` compiles to a speculation (`ContractPredicate`, which
recovers from a predicate that cannot be evaluated); preconditions and
postcondition captures are emitted at function entry, constructors and
destructors included, and when a function has postconditions every return
jumps to one epilogue that checks them.  A scalar or reference result is
kept in a local the result name denotes; a class result is the object
behind the RVO pointer.  `emitCleanup` stops at the scope holding the
captures, which a return must not destroy before the postconditions read
them.  `PredicateRollback` (InterpState) is the interpreter's undo of a
predicate's modifications: it saves a block the first time a predicate
writes or frees it and restores it in place, reviving a freed allocation
and discarding one the predicate leaked (a violation).  The interpreter
builds the global of a constant variable it has not met yet -- one read
from a precompiled header -- by evaluating its initializer again;
`EvalStatus::ContractViolationsReported` keeps that evaluation from
reporting again the observed violations reported where the initializer was
first evaluated (`pch-constexpr-violation-not-rediagnosed.cpp`).
`clang/test/Contracts/lit.local.cfg`'s `contracts-bytecode` parameter runs
the directory under the interpreter.

## Compile gap
Needs `1020-p2900-base-ast` for `ContractStmt` and `ContractResultBindingDecl`,
`1060-p2900-base-sema-core` for the semantic resolution `ensureCESemantic`
performs, and `1000-p2900-base-basic` for the semantic enumeration; all
three precede it.

**Drops `1060-p2900-base-sema-core`'s scaffold
`constexpr-not-yet-implemented`** (a contract assertion made a constant
evaluation fail with a "not yet implemented" note) and its test: this
commit evaluates them.  The two-phase constant initialization of
[expr.const]/2 is here too -- `VarDecl::recheckForConstantInitialization`,
the `EvaluatedStmt` and `EvalStatus` bits it reads, its `SemaDecl.cpp` caller
and the diagnostics -- since nothing before this commit skips a contract
assertion during constant evaluation.  The tests of earlier commits that
constant-evaluate a contract are re-homed here.

`EvaluateContract` names `CES::NoexceptObserve`, which is **P4298's**, five
commits later at `4800-p4298`.  Nothing needs stubbing -- the enumerator
itself is `1000-p2900-base-basic`'s, since the base enumeration carries
every semantic and the gating is applied elsewhere -- but the comment
explaining that the noexcept variants are indistinguishable from their
plain counterparts during constant evaluation describes behaviour that
cannot be exercised until `4800-p4298` lands.

**Behaviour trap:** omitting this commit costs no diagnostic at runtime and
produces no build failure.  A contract in a `constexpr` function simply is
not evaluated at compile time, so a precondition that a constant expression
violates is accepted silently and then checked -- correctly -- only when
the same function runs.

## Contents
- clang/lib/AST/ByteCode/Compiler.cpp : #0, #1, #2, #3, #4, #5, #5:0, #5:2, #6, #7, #8, #9, #10, #11, #13, #14, #15, #16, #17, #18, #19, #20
- clang/lib/AST/ByteCode/Block.h : *
- clang/lib/AST/ByteCode/ByteCodeEmitter.cpp : #0, #5
- clang/lib/AST/ByteCode/ByteCodeEmitter.h : #1, #2
- clang/lib/AST/ByteCode/Context.cpp : *
- clang/lib/AST/ByteCode/Context.h : *
- clang/lib/AST/ByteCode/DynamicAllocator.cpp : *
- clang/lib/AST/ByteCode/DynamicAllocator.h : *
- clang/lib/AST/ByteCode/EvalEmitter.cpp : *
- clang/lib/AST/ByteCode/EvalEmitter.h : #1, #2, #3
- clang/lib/AST/ByteCode/InitMap.h : *
- clang/lib/AST/ByteCode/InterpBuiltin.cpp : *
- clang/lib/AST/ByteCode/InterpState.h : *
- clang/include/clang/AST/SemaProxy.h : *
- clang/include/clang/Sema/SemaProxy.h : *
- clang/lib/Sema/SemaProxy.cpp : *
- clang/lib/Frontend/ASTUnit.cpp : *
- clang/lib/Frontend/CompilerInvocation.cpp : #10, #13
- clang/lib/Sema/Sema.cpp : #0:0
- clang/test/Contracts/constexpr-contract-observe-not-constant-init.cpp : *
- clang/include/clang/Options/Options.td : @semantic:0, @semantic:4, @semantic:8
- clang/lib/Driver/ToolChains/Clang.cpp : @ConstructJob:1
- clang/test/Contracts/bytecode-constexpr-contract-reporting.cpp : *
- clang/test/Contracts/constexpr-predicate-leak.cpp : *
- clang/test/Contracts/consteval-call-in-template-pre.cpp : *
- clang/test/Contracts/violation-never-immediate-escalates.cpp : *
- clang/test/Contracts/constexpr-diagnose-if-speculative.cpp : *
- clang/test/Contracts/union-defaulted-assign-contract-constexpr.cpp : *
- clang/lib/AST/ByteCode/Compiler.h : #0, #2
- clang/lib/AST/ByteCode/EvalSettings.h : *
- clang/lib/AST/ByteCode/Interp.cpp : #0, #1, #2, #3, #4, #7, #8, #9
- clang/lib/AST/ByteCode/Interp.h : *
- clang/lib/AST/ByteCode/InterpState.cpp : *
- clang/lib/AST/ByteCode/Opcodes.td : *
- clang/lib/AST/ByteCode/State.h : #0, #1, #3, #4, #5
- clang/lib/AST/ExprConstant.cpp : @namespace, #35, #44, @findCompleteObject, @EvaluateStmt, @EvaluatePreContracts, @EvaluatePostContracts, @HandleFunctionCall, #23:0, #26:1, #27:0, #27:2, #27:4, #28, #29, #30:0, #30:2, #31:0, #31:2, #31:4, #32, #33, @isPotentialConstantExpr:0, @isPotentialConstantExpr:2, @doEvaluateInitializer, @VisitDeclRefExpr, @VisitVarDecl, /ContractViolation/, /Report\.finish\(/, /MustBeConstant/, #14, #15, /InPredicate\(/, #55, #57, #59, #61, #68, #75, #77, #79, #83, #88
- clang/test/Contracts/Sema/expr.const.cpp : *
- clang/test/Contracts/constexpr-postcondition-violation.cpp : *
- clang/test/Contracts/p2900-constexpr-potential-postcondition.cpp : *
- clang/test/Contracts/contract-constexpr-multi-observe.cpp : *
- clang/test/Contracts/contract-constexpr-observe-cap.cpp : *
- clang/test/Contracts/contract-constexpr-repeat-call.cpp : *
- clang/test/Contracts/contract-constexpr-repeat-call-shapes.cpp : *
- clang/test/Contracts/contract-constexpr-side-effect.cpp : *
- clang/test/Contracts/contract-postcondition-constexpr.cpp : *
- clang/test/Contracts/constexpr-contract-every-violation.cpp : *
- clang/test/Contracts/constexpr-contract-array-bound.cpp : *
- clang/test/Contracts/constexpr-contract-observe-warning-once.cpp : *
- clang/test/Contracts/matrix-notional-[eioq]*.cpp : *
- clang/test/Contracts/contract-constexpr-side-effect-rollback.cpp : *
- clang/test/Contracts/contract-constexpr-side-effect-nested.cpp : *
- clang/test/Contracts/contract-constexpr-side-effect-warn.cpp : *
- clang/test/Contracts/contract-constexpr-throwing-predicate*.cpp : *
- clang/test/Contracts/contract-nested-modifiable-tracker.cpp : *
- clang/test/Contracts/contract-assume-nesting-permutations.cpp : *
- clang/test/Contracts/contract-discardable-evaluation.cpp : *
- clang/test/Contracts/constexpr-dtor-contracts-constant-destruction.cpp : *
- clang/test/Contracts/constexpr-contract-manifest-codegen.cpp : *
- clang/include/clang/AST/Expr.h : /EvaluateNarrowingSourceWithContracts/, /SkippedContract = false;/
- clang/include/clang/Sema/Overload.h : *
- clang/lib/Sema/SemaInit.cpp : *
- clang/lib/Sema/SemaOverload.cpp : @getNarrowingKind, /param ContractDiags/, @BuildConvertedConstantExpression, @EvaluateConvertedConstantExpression
- clang/test/Contracts/braced-init-narrowing-contract.cpp : *
- clang/test/Contracts/Runnable/braced-init-narrowing-contract-run.cpp : *
- clang/include/clang/Sema/Sema.h : #9
- clang/include/clang/Sema/TemplateDeduction.h : *
- clang/lib/Sema/SemaConcept.cpp : *
- clang/lib/Sema/SemaContract.cpp : /^class SemaContractReportContext final$/, /^  unsigned getTemplateContextID\(\) override \{$/, /^  unsigned getID\(const Decl \*D, ArrayRef<TemplateArgument> Args\) \{$/, @installContractReportContext, @EmitKeptValueContractDiagnostics, /^\/\/ Contract violations found where an evaluation keeps its value\.$/
- clang/lib/Sema/SemaExpr.cpp : #17, #18
- clang/lib/Sema/SemaType.cpp : #0
- clang/test/Contracts/sfinae-contract-report.cpp : *
- clang/test/Contracts/Runnable/sfinae-contract-report-run.cpp : *
- clang/test/Contracts/constexpr-ctor-contracts.cpp : *
- clang/test/Contracts/constexpr-dtor-contracts.cpp : *
- clang/test/Contracts/constexpr-observe-nonconstant-predicate.cpp : *
- clang/test/Contracts/constexpr-post-reference-result.cpp : *
- clang/test/Contracts/constexpr-result-name-subobject.cpp : *
- clang/test/Contracts/contract-classtemplate-pack-member-fold-constexpr.cpp : *
- clang/test/Contracts/contract-repeated-location-constexpr.cpp : *
- clang/test/Contracts/constexpr-object-lifetime.cpp : *
- clang/test/Contracts/constexpr-postcondition-param-address.cpp : *
- clang/test/Contracts/definition-omits-contracts-constexpr.cpp : *
- clang/test/Contracts/observe-warning-unused-var-eval.cpp : *
- clang/test/Contracts/Sema/basic.contract.eval.cpp : *
- clang/test/Contracts/contract-on-function-type-alias-constexpr.cpp : *
- clang/include/clang/AST/Decl.h : #6, #7, #9
- clang/lib/AST/Decl.cpp : #0, #4, #5, #6, #7
- clang/lib/Sema/SemaDecl.cpp : #21, #22, #23, #24
- clang/include/clang/Basic/DiagnosticSemaKinds.td : /\bdef\s+err_constexpr_contract_failure\b/, /\bdef\s+warn_constexpr_contract_failure\b/, /\bdef\s+err_contract_constant_initialization_failed\b/, /\bdef\s+note_initialization_changed_contract_semantic\b/
- clang/test/Contracts/result-name-deduced.cpp : *
- clang/test/Contracts/lambda-declaration-entities-constexpr.cpp : #0
- clang/test/Contracts/pch-contracts-constexpr.cpp : *
- clang/test/Contracts/pch-contract-semantic.cpp : *
- clang/test/Contracts/musttail-postcondition-ignore.cpp : *
- clang/test/Contracts/result-name-lambda-enclosing-scope-constexpr.cpp : *
- clang/test/Contracts/explicit-spec-member-template-contracts-constexpr.cpp : *
- clang/test/Contracts/self-name-in-own-contract-constexpr.cpp : *
- clang/test/Contracts/predicate-instantiation-in-initializers.cpp : *
- clang/test/Contracts/result-name-copy-capture-deduced-constexpr.cpp : *
- clang/test/Contracts/constification-constexpr.cpp : *
- clang/test/Contracts/lambda-contract-diagnostics-constexpr.cpp : *
- clang/test/Contracts/constexpr-result-name-in-lambda.cpp : #0
- clang/test/Contracts/immediate-escalation-contract-assert.cpp : *
- clang/test/Contracts/constexpr-immediate-invocation-contracts.cpp : *
- clang/test/Contracts/constexpr-contract-manifestly-constant-contexts.cpp : *
- clang/test/Contracts/constexpr-structor-lambda-contracts.cpp : *
- clang/test/Contracts/constexpr-predicate-step-count.cpp : *
- clang/test/Contracts/pch-constexpr-violation-not-rediagnosed.cpp : *
- clang/test/Contracts/module-importer-semantic-constexpr.cpp : *
- clang/test/Contracts/contract-analysis-based-warnings.cpp : *
- clang/test/Contracts/constexpr-builtin-constant-p-contract-violation.cpp : *
