---
id: 1100-p2900-base-codegen
subject: '[clang][contracts][P2900] emit contract checks'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
Emitting a contract, for the two semantics that need no violation object
and no runtime: `CGContracts.{h,cpp}`, and the hooks in `CodeGenFunction`
that place preconditions, postconditions and `contract_assert` in a
function's IR.

The shape is one check per contract, emitted according to its runtime
semantic: `ignore` emits nothing and `quick_enforce` traps.
`emitCheckForSemantic` is where that decision becomes IR, and
`EmitContractStmtAsFullStmt` is the entry point for a `contract_assert` in
statement position.  `observe` and `enforce` -- the violation object, the
`__cxa_` entry points and the handler call -- are
`1170-p2900-base-codegen-handler`'s; until then they
are rejected at code generation as not yet implemented, so
`-fsyntax-only` and constant evaluation are unaffected.

Things a reviewer should look at:

**The trap block is shared per function, not per contract.**
`SharedTrapBlock` is emitted once, by `FinishFunction` if any check used
it, and every `quick_enforce` check branches to it; the branch to it is
weighted unlikely, as `[[unlikely]]` would mark it.

**`ExitCXXTryStmtWithCatchIR` is new general CodeGen machinery, not
contract-specific.**  A contract whose predicate throws has to be caught
and turned into a violation -- under `quick_enforce`, a trap -- which needs
a catch-all `try` whose handler is IR this file generates rather than a
`CXXCatchStmt` from the AST.  Nothing in `CGException.cpp` could do that
before.  It asserts its narrow contract -- exactly one handler, no
exception declaration -- and otherwise mirrors `ExitCXXTryStmt` including
the discard-if-nothing-can-throw path
(`contract-quick-enforce-throwing-predicate-uninit.cpp`).

`CGCall.cpp`'s four changes are all in `EmitFunctionEpilog`: postconditions
run after the return value exists and before the function returns, and that
is the only place that ordering can be expressed.  `EmitPostContracts`
emits nothing into a return block nothing branches to (a body that never
returns), which `FinishFunction` erases: checks there would split the
epilogue and leave its `ret` using a value from the erased block (the test,
`post-noreturn-body.cpp`, uses the default semantic and so is
`1170-p2900-base-codegen-handler`'s).  `CGDecl` only teaches `EmitDecl` the
new declaration kinds: a contract specifier and a result name never appear
in a declaration statement, and a postcondition capture is emitted as the
local variable it is.  `CGDebugInfo` needs nothing (`codegen-debug-info.cpp`,
also `1170`'s).  The epilogue emits the postconditions with debug info
disabled, since the function's lexical scopes may have ended, but each
check is given its postcondition's location in the function's subprogram,
so a debugger stepping into a violated postcondition lands on the
`post(...)` rather than the `return`
(`codegen-postcondition-debug-location.cpp`).  `GetAddrOfUnnamedGlobalConstantDecl` gains a name
parameter, defaulted to the old `.constant`; its one other caller, naming the
violation object, is `1170`'s -- the declaration's hunk also carries
`checkContractCodeGenABI`, so it cannot be divided.

**A body holding a contract evaluation may not be the body that runs.**
The evaluation semantic may differ between translation units, also between
the copies of one inline function, template instantiation or C99 inline
definition ([basic.contract.eval]); the linker keeps one of them.  So
`noteContractEvaluation`, called for every evaluation
`EmitContractStmtAsFullStmt` emits, records that the function holds one,
and `GenerateCode` then skips `TryMarkNoThrow` when the definition is not
exact (`linkonce_odr`, `weak_odr`, `available_externally`; `weak` was
already skipped): a copy whose assertion is ignored here may call a
throwing violation handler there, and callers compiled with "cannot throw"
would drop their landing pads.  LLVM takes no other fact from an inexact definition, so
this is the one Clang-side inference that leaked; implicit checks never
call `noteContractEvaluation`.  `CodeGenFunction.cpp` has the guard,
`CGContracts.cpp` the note, `CodeGenFunction.h` the flag; the tests are
`6970-refinable-body-tests`.

**A destructor with contract assertions is never an alias of its base's.**
With constructor aliases on and optimization, `TryEmitBaseDestructorAsAlias`
emits a base-object destructor whose body is empty, whose members need no
destruction and whose one base with a nontrivial destructor is at offset 0
as an alias of that base's base-object destructor; an empty body still
evaluates the destructor's contract assertions, so a destructor with any is
emitted as a function of its own (`dtor-contracts-base-alias.cpp`, which
uses the default semantic and so is `1170`'s).

**Where a constructor's and a destructor's checks go (Itanium variants).**
A destructor's preconditions are evaluated after its vtable pointers are
set ([class.cdtor]; `canSkipVTablePointerInitialization` no longer elides
the store for a destructor with a precondition) and inside the cleanups
that destroy its subobjects (`EmitDestructorPreconditions`), so a handler
exiting via an exception destroys them ([except.ctor]); with a
function-try-block, ahead of it, under EH-only cleanups
(`pushSubobjectEHCleanups`).  Its postconditions follow the destruction of
every subobject: for a class with virtual bases, the complete-object
destructor runs the body itself rather than calling the base-object one
(`completeDestructorRunsBody`), which destroys no virtual base -- no symbol
changes.  A constructor's postconditions are evaluated under EH-only
cleanups for its subobjects, or for a delegating constructor its
destructor (`pushConstructorPostconditionEHCleanups`, from
`EmitPostContracts`).  Postconditions are evaluated before callee-destroyed
parameters (`[[clang::trivial_abi]]`) are destroyed, from the prologue
cleanup P3098's captures use (`GenerateCode`).  A coroutine's exception
slots created by a precondition's landing pad ahead of `llvm.coro.begin`
are kept off the frame (`CGCoroutine.cpp`; the test,
`coroutine-pre-exn-slot-codegen.cpp`, is `1170`'s).  The EH-only cleanups
above, and `EmitPostContractsWithRetvalCleanup`'s destruction of the
returned object, exist for a violation handler exiting via an exception,
which only `1170` makes possible; they are here because the placement code
that calls them is.

**Itanium only.**  `checkContractCodeGenABI` reports a contract assertion
reaching code generation under the Microsoft ABI as not yet implemented
(`err_contract_codegen_cxx_abi`, after `5000-p4299`'s diagnostic in the
same hunk): the layout above, and caller-destroyed parameters, are what the
checks are placed for.  `codegen-darwin.cpp` covers the Apple variants.

**A later-defaulted union copy constructor makes its own copy.**  A union's
copy or move constructor is otherwise replaced by a copy of the object
representation at the call, which the AST does not model.  Defaulted on a
later declaration with contracts it is called instead, so that they are
evaluated (`isMemcpyEquivalentSpecialMember`), and `EmitConstructorBody`
emits the copy between its preconditions and its postconditions;
assignment already copies in its body
(`Runnable/union-defaulted-copy-contract-run.cpp`).

**The P3595 dispatch's continuation is P3595's.**  `emitCheckForSemantic`
takes the assertion and the semantic only; the dynamic dispatch of
`2400-p3595` passes the block its arms rejoin through
`ContractDispatchContinue`, which the check takes and clears.  The
prologue cleanup that evaluates the postconditions ahead of the
prologue's other cleanups (`EmitPendingPostContracts`) is this commit's:
the parameters a callee destroys need it, and P3098's captures reuse it.

## Compile gap
Needs `1020-p2900-base-ast` for `ContractStmt`, `1060-p2900-base-sema-core`
and `1070-p2900-base-sema-predicate-scope` for a predicate that has been
checked, and `1000-p2900-base-basic` for the semantic enumeration.  All
precede it.

**Drops `1060-p2900-base-sema-core`'s scaffold
`codegen-not-yet-implemented`** (every contract assertion reaching code
generation rejected) and its test: its `EmitStmt` case and prologue loop
are where this commit's `ContractStmtClass` case and precondition emission
go.  Its own scaffold below narrows the rejection to `observe` and
`enforce`.

**Scaffold `not-yet-implemented`, owned by
`1170-p2900-base-codegen-handler`: `observe` and `enforce` are not yet
implemented (E227.9).**  This commit has no violation object and no handler
call, so standing alone it must reject the two semantics rather than emit a
check that cannot report.  Four edits to `CGContracts.cpp`
(`scaffolds/1100-p2900-base-codegen/not-yet-implemented.patch`), all dropped
by `1170`, whose content they stand in for:

* `EmitContractStmtAsFullStmt`, once the semantic is resolved: for
  `observe` or `enforce`, report the assertion through
  `CGM.ErrorUnsupported` ("cannot compile this contract assertion with the
  observe or enforce evaluation semantic yet") and return.  The default
  semantic is `enforce`, so this rejects every contract not configured
  `ignore` or `quick_enforce`.
* The switch choosing the emission style has no `Enforce` or `Observe`
  case here, which `-Wswitch` reports; they join the unreachable cases.
* `emitCheckForSemantic`'s shared-block choice names both shared blocks in
  one conditional expression; here it returns the trap block alone.
* The catch body's trap branch is an `else if` hanging from `1170`'s
  handler branch; here it is a plain `if`, under a comment that does not
  promise a handler.

It also creates its test, `not-yet-implemented-observe-enforce.cpp`:
the default and `observe`/`enforce` rejected at each kind of assertion,
`ignore` and `quick_enforce` compiled, nothing diagnosed under
`-fsyntax-only`.

**What a user meets here.**  Since `enforce` is the default, compiling a
program with contracts to code at this commit is an error -- "cannot
compile this contract assertion with the observe or enforce evaluation
semantic yet" -- at every contract assertion that reaches code generation,
until `-fcontract-evaluation-semantic=ignore` or `=quick_enforce` is
given (the latter traps on a contract violation, with no violation handler
and no runtime library).  `-fsyntax-only` and constant evaluation are
unaffected, and the tests of this commit that generate code pass one of
the two.  `1170-p2900-base-codegen-handler` removes the error.

**Behaviour trap:** `EmitContractStmtAsFullStmt` reads
`S.ensureRuntimeSemantic`, which without `2400-p3595` answers with the
translation unit's semantic (`-fcontract-evaluation-semantic`, the base
resolver, E248) for every assertion.  That is the base facility's whole
answer, not a fallback: a build stopping here has no per-assertion
configuration to ignore, since the options that configure it are
`2400-p3595`'s too.

## Scaffolds
- not-yet-implemented : owner 1170-p2900-base-codegen-handler

## Contents
- clang/lib/CodeGen/CGClass.cpp : #0:0, #0:2, @completeDestructorRunsBody, /^  \/\/ Contracts: a function-try-block does not cover the preconditions$/, #5:0, #5:2, /^    \/\/ Contracts: the preconditions see the class's own final overriders$/, @EmitDestructorPreconditions, @pushSubobjectEHCleanups, @pushConstructorPostconditionEHCleanups, /^  \/\/ A union's copy or move constructor is otherwise replaced by a copy of the$/
- clang/lib/CodeGen/CGCXX.cpp : #1:0
- clang/lib/CodeGen/CGCall.cpp : #0, #1, #2, /^llvm::Value \*CodeGenFunction::EmitPostContracts\(llvm::Value \*RV\) \{$/, /^  ContractSpecifierDecl \*CSD = FD \? FD\->getContractsInEffect\(\) : nullptr;$/, /^    EmitStmt\(CA\);$/, /^  return RV;$/
- clang/lib/CodeGen/CGContracts.cpp : @MapContractParameters, @checkContractCodeGenABI, /CGContracts\.cpp - Emit LLVM Code/, /^#include "TargetInfo\.h"$/, @clang, @Enforce, @QuickEnforce, @Observe, @Ignore, @PredicateFailed:1, @CodeGen, @ContractEmissionStyle:0, @ContractEmissionStyle:2, @CurrentContractInfo:0, @CurrentContractInfo:2, @CreateTrap, @CreateTrapBlock, @SharedTrapBlock, /SharedTrapBlock\(\) = default/, @CurContract, /^\/\/ Saves and restores the enclosing contract: a contract_assert in a statement$/, @Create, @BasicBlock:0, @EmitContractStmt, @noteContractEvaluation:0, @noteContractEvaluation:2, /^void CodeGenFunction::emitCheckForSemantic\($/, /^  \/\/ A semantic that checks nothing emits nothing\.$/, /^  const auto Style = \[&\]\(\) \{$/, /^    case QuickEnforce:$/, /^    case ContractEvaluationSemantic::End:$/, /^    case ContractEmissionStyle::Shared:$/, /^  CurrentContractInfo CCInfo\{\};$/, /^  CurrentContractRAII CurContractRAII\(\*this, CCInfo\);$/, /^  if \(GuardPredicate\) \{$/, /^      \} else if \(Semantic == QuickEnforce\) \{$/, /^  \/\/ The violation arm is unlikely, as \[\[unlikely\]\] would mark it, under every$/, /^  EmitBlock\(End\);$/, #0:30, /^void CodeGenFunction::EmitContractStmtAsFullStmt\(const ContractStmt &S\) \{$/, /^  emitCheckForSemantic\(S, Semantic\);$/, /^struct CGContractData \{$/, /^  std::optional<SharedTrapBlock> TrapBlock;$/, /^  SharedTrapBlock &GetSharedTrapBlock\(CodeGenFunction &CGF\) \{$/, /^\} \/\/ namespace clang::CodeGen$/, /^\/\/ Build a synthetic try\/catch whose sole handler is a catch\-all with an empty$/
- clang/lib/CodeGen/CGDecl.cpp : #0
- clang/lib/CodeGen/CGException.cpp : #1
- clang/lib/CodeGen/CGStmt.cpp : #0, #3, #6
- clang/lib/CodeGen/CMakeLists.txt : /^  CGContracts\.cpp$/
- clang/lib/CodeGen/CodeGenFunction.cpp : #0, #1, #3:1, #4, #6, #7, /^  \/\/ Contracts: another translation unit's copy of a function may evaluate$/, /^  \/\/ Emit the preconditions in lexical order\.  A constructor or destructor$/, /^    \/\/ Ahead of the parameters' destruction \(\[expr\.call\]\) when the callee$/, /^\/\/ The postconditions are evaluated before the cleanups the prologue pushed:$/
- clang/lib/CodeGen/CodeGenFunction.h : #0, #2, #3:0, #3:4, #5, #8, /^  \/\/\/ Violation blocks shared by the function's contract checks: the trap every$/, /^  void EmitContractStmt\(const ContractStmt &S\);$/, /^private:$/, /^public:$/
- clang/lib/CodeGen/CodeGenModule.cpp : #5, #6
- clang/lib/CodeGen/CodeGenModule.h : #2
- clang/test/Contracts/contract-quick-enforce-throwing-predicate-uninit.cpp : *
- clang/test/Contracts/likely-attribute-before-contract-assert-eval.cpp : *
- clang/lib/CodeGen/CGCoroutine.cpp : /^  \/\/ Contracts: a precondition whose evaluation may throw has a landing pad$/, /^  \/\/ Contracts: keep slots used before llvm\.coro\.begin out of the coroutine$/
- clang/lib/CodeGenUtils/ClassUtils.cpp : /^  \/\/ Contracts: a precondition may make a virtual call, which must reach the$/
- clang/include/clang/Basic/DiagnosticFrontendKinds.td : #0:1
- clang/test/Contracts/post-callee-destroyed-param-codegen.cpp : *
- clang/test/Contracts/dtor-post-after-virtual-base-codegen.cpp : *
- clang/test/Contracts/dtor-pre-virtual-call-vptr-codegen.cpp : *
- clang/test/Contracts/codegen-microsoft-abi.cpp : *
- clang/test/Contracts/codegen-darwin.cpp : *
- clang/test/Contracts/codegen-postcondition-debug-location.cpp : *
- clang/test/Contracts/matrix-notional-codegen-ignore*.cpp : *
- clang/test/Contracts/matrix-notional-codegen-O2-ignore*.cpp : *
- clang/test/Contracts/matrix-notional-codegen-quick-enforce*.cpp : *
- clang/test/Contracts/matrix-notional-codegen-O2-quick-enforce*.cpp : *
- clang/lib/CodeGen/CGExpr.cpp : /^  if \(const auto \*RND = dyn_cast<ContractResultBindingDecl>\(ND\)\) \{$/
- clang/test/Contracts/contract-assert-objc-contexts-codegen.mm : *
- clang/test/Contracts/module-imported-member-template-generic-lambdas.cpp : *
- clang/test/Contracts/module-imported-member-instantiation-contracts.cpp : *
- clang/test/Contracts/predicate-immediate-invocation.cpp : *
- clang/test/Contracts/contract-lambda-numbering-across-tus.cpp : *
- clang/test/Contracts/contract-lambda-numbering-redeclaration.cpp : *
- clang/test/Contracts/contract-lambda-mangling-scope.cpp : *
- clang/test/Contracts/contract-lambda-mangling-scope-module.cpp : *
- clang/test/Contracts/lambda-own-contracts-in-contract-specifier-codegen.cpp : *
- clang/test/Contracts/contract-local-entity-mangling-scope.cpp : *
- clang/test/Contracts/contract-lambda-own-local-entity-mangling.cpp : *
- clang/test/Contracts/contract-lambda-own-local-class-mangling.cpp : *
- clang/test/Contracts/stmt-expr-local-class-lambda-deduced-post.cpp : *
- clang/test/Contracts/stmt-expr-static-structured-binding-lambda-pre.cpp : *
- clang/test/Contracts/contract-block-mangling-scope.cpp : *
- clang/test/Contracts/module-contract-lambda-separate-definition.cpp : *
- clang/test/Contracts/codegen-ignore-evaluates-nothing.cpp : *
- clang/test/Contracts/constexpr-dtor-contract-destruction-codegen.cpp : *
- clang/test/Contracts/musttail-precondition.cpp : *
- clang/test/Contracts/defaulted-after-declaration-contracts-codegen.cpp : *
- clang/test/Contracts/module-two-phase-lambda-predicates.cpp : *
