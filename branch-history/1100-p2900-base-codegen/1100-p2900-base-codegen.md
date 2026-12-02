---
id: 1100-p2900-base-codegen
subject: '[clang][contracts][P2900] emit contract checks'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
Emitting a contract: `CGContracts.{h,cpp}`, and the hooks in
`CodeGenFunction` that place preconditions, postconditions and
`contract_assert` in a function's IR.

The shape is one check per contract, emitted according to its runtime
semantic: `ignore` emits nothing, `observe` and `enforce` call the
violation handler and then continue or terminate, and `quick_enforce`
traps.  `emitCheckForSemantic` is where that decision becomes IR, and
`EmitContractStmtAsFullStmt` is the entry point for a `contract_assert` in
statement position.

Three things a reviewer should look at:

**The violation object is a constant, built once and shared.**
`BuildContractViolationInfo` asks the AST for the `UnnamedGlobalConstantDecl`
describing the violation -- source location, kind, semantic -- and
`FinishViolationInfo` patches the descriptor-table pointer into field 0.
The patching is what it looks like: the constant is rebuilt with one
operand replaced, because the table it must point at is not known when the
AST builds the object.  Sharing matters -- a contract in a hot function
otherwise costs a fresh global per evaluation site.

**Enforce and trap blocks are shared per function, not per contract.**
`SharedEnforceBlock` and `SharedTrapBlock` are emitted once and branched to
from every check with the same kind, which is why the enforce block is keyed
by contract kind rather than hardcoded: a function with a precondition and
a postcondition reports each as its own kind through one block each.

**`ExitCXXTryStmtWithCatchIR` is new general CodeGen machinery, not
contract-specific.**  A contract whose predicate throws has to be caught
and turned into a violation, which needs a catch-all `try` whose handler is
IR this file generates rather than a `CXXCatchStmt` from the AST.  Nothing
in `CGException.cpp` could do that before.  It asserts its narrow contract
-- exactly one handler, no exception declaration -- and otherwise mirrors
`ExitCXXTryStmt` including the discard-if-nothing-can-throw path.

`CGCall.cpp`'s four changes are all in `EmitFunctionEpilog`: postconditions
run after the return value exists and before the function returns, and that
is the only place that ordering can be expressed.  `EmitPostContracts`
emits nothing into a return block nothing branches to (a body that never
returns), which `FinishFunction` erases: checks there would split the
epilogue and leave its `ret` using a value from the erased block
(`post-noreturn-body.cpp`).  `CGDecl` only teaches
`EmitDecl` the new declaration kinds: a contract specifier and a result
name never appear in a declaration statement, and a postcondition capture is
emitted as the local variable it is.  `CGDebugInfo` needs nothing:
`codegen-debug-info.cpp` compiles contract checks, the synthetic catch-all
`try` among them, with debug information on an assertions build.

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
would drop their landing pads (CLANG-824, the refinable-body design's
direction B).  LLVM takes no other fact from an inexact definition, so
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
emitted as a function of its own.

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
are kept off the frame (`CGCoroutine.cpp`).

**Itanium only.**  `checkContractCodeGenABI` reports a contract assertion
reaching code generation under the Microsoft ABI as not yet implemented
(`err_contract_codegen_cxx_abi`, after `5000-p4299`'s diagnostic in the
same hunk): the layout above, and caller-destroyed parameters, are what the
checks are placed for.  `codegen-darwin.cpp` covers the Apple variants.

## Compile gap
Needs `1020-p2900-base-ast` for `ContractStmt` and
`ASTContext::BuildViolationObject`, `1060-p2900-base-sema-core` and
`1070-p2900-base-sema-predicate-scope` for a predicate that has been
checked, and `1000-p2900-base-basic` for the semantic enumeration.  All
precede it.

**The violation handler it calls does not exist yet.**
`EmitCxaContractViolationCall` emits a call to the `__cxa_` entry point
that `2200-libcontracts` provides, twelve hundred lines later.  Standing
alone this links only against a stub definition of that entry point;
`2200-libcontracts` replaces it with the real runtime.  The declaration
side needs nothing -- CodeGen emits the prototype itself.

`getOrCreateDescriptorTable` takes a `HasLocalHandler` parameter that is
always `false` here.  The `true` path is P3400's local violation handler,
`4260-p3400-facet-local-violation-handler`; the parameter is present from
the start because threading it through later would touch every caller.

**Behaviour trap:** `EmitContractStmtAsFullStmt` reads
`S.ensureRuntimeSemantic`, which without `2400-p3595` always answers with
the default for the contract's kind.  So a build stopping here evaluates
every contract at its default semantic and silently ignores any
configuration, rather than failing to build.

## Contents
- clang/test/Contracts/module-pcm-codegen-semantic.cpp : *
- clang/test/Contracts/Runnable/union-defaulted-copy-contract-run.cpp : *
- clang/lib/CodeGen/CGClass.cpp : #0:0, #0:2, @completeDestructorRunsBody, /^  \/\/ Contracts: a function-try-block does not cover the preconditions$/, #4:0, #4:2, /^    \/\/ Contracts: the preconditions see the class's own final overriders$/, @EmitDestructorPreconditions, @pushSubobjectEHCleanups, @pushConstructorPostconditionEHCleanups
- clang/lib/CodeGen/CGCXX.cpp : #1:0
- clang/lib/CodeGen/CGCall.cpp : #0, #1, #2, #3:0, #3:2, #3:4
- clang/lib/CodeGen/CGContracts.cpp : @MapContractParameters, @checkContractCodeGenABI, /CGContracts\.cpp - Emit LLVM Code/, /^#include "TargetInfo\.h"$/, @clang, @Enforce, @QuickEnforce, @Observe, @Ignore, @PredicateFailed, @ExceptionRaised, @CodeGen, @ContractEmissionStyle, @CurrentContractInfo, @SharedEnforceBlock, /SharedEnforceBlock\(\) = default/, @CreateTrap, @CreateTrapBlock, @SharedTrapBlock, /SharedTrapBlock\(\) = default/, @CGContractData, @CurContract, @CurrentContractRAII, @Create, @BasicBlock, @getOrCreateDescriptorTable, @EmitCxaContractViolationCall, @EmitContractStmt, @BuildContractCatchAllTry, @Constant, @BuildContractViolationInfo, @EmitContractStmtAsFullStmt:0, @EmitContractStmtAsFullStmt:6, @emitContractDataBlock, @emitCheckForSemantic:0, @emitCheckForSemantic:4, @noteContractEvaluation:0, @noteContractEvaluation:2, @emitCheckForSemantic:6, @emitCheckForSemantic:9, @GetCxaEntryPointName:0, @GetCxaEntryPointName:2, @GetCxaEntryPointName:4
- clang/lib/CodeGen/CGDecl.cpp : #0, #1
- clang/lib/CodeGen/CGException.cpp : #1
- clang/lib/CodeGen/CGStmt.cpp : #0, #3, #6
- clang/lib/CodeGen/CMakeLists.txt : /^  CGContracts\.cpp$/
- clang/lib/CodeGen/CodeGenFunction.cpp : #0, #1, #3, #4, #6, #7, #9:1, /^  \/\/ Contracts: another translation unit's copy of a function may evaluate$/
- clang/lib/CodeGen/CodeGenFunction.h : #0, #1, #2:0, #2:4, #4, #7, #8, #8:0
- clang/lib/CodeGen/CodeGenModule.cpp : #5, #6
- clang/lib/CodeGen/CodeGenModule.h : #2
- clang/test/Contracts/codegen-debug-info.cpp : *
- clang/test/Contracts/contract-check-unlikely-codegen.cpp : *
- clang/test/Contracts/post-noreturn-body.cpp : #0:0, #0:2, @int_loop, @void_loop, @named_loop, @int_throw, @int_noreturn_call, @int_unreachable, @ref_throw, @a, @small_throw, @Big, @big_throw, @complex_throw, @flow_off, @small_die, @big_die, @pre_post, @assert_loop, @one_path:0, @call_lambda
- clang/test/Contracts/dtor-contracts-base-alias.cpp : *
- clang/test/Contracts/contract-quick-enforce-throwing-predicate-uninit.cpp : *
- clang/test/Contracts/pch-checked-contract.cpp : *
- clang/test/Contracts/pch-contract-predicate-can-throw.cpp : *
- clang/test/Contracts/likely-attribute-before-contract-assert-eval.cpp : *
- clang/lib/CodeGen/CGCoroutine.cpp : /^  \/\/ Contracts: a precondition whose evaluation may throw has a landing pad$/, /^  \/\/ Contracts: keep slots used before llvm\.coro\.begin out of the coroutine$/
- clang/lib/CodeGenUtils/ClassUtils.cpp : /^  \/\/ Contracts: a precondition may make a virtual call, which must reach the$/
- clang/include/clang/Basic/DiagnosticFrontendKinds.td : #0:1
- clang/test/Contracts/post-callee-destroyed-param-codegen.cpp : *
- clang/test/Contracts/dtor-post-after-virtual-base-codegen.cpp : *
- clang/test/Contracts/dtor-pre-virtual-call-vptr-codegen.cpp : *
- clang/test/Contracts/coroutine-pre-exn-slot-codegen.cpp : *
- clang/test/Contracts/codegen-microsoft-abi.cpp : *
- clang/test/Contracts/codegen-darwin.cpp : *
