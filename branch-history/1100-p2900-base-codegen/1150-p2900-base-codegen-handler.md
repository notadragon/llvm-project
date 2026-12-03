---
id: 1150-p2900-base-codegen-handler
subject: '[clang][contracts][P2900] emit observe and enforce checks'
depends: [1100-p2900-base-codegen]
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
`observe` and `enforce`: the violation object, the calls to the `__cxa_`
violation entry points, and the per-function enforce blocks -- everything
`1100-p2900-base-codegen` leaves out so that `ignore` and `quick_enforce`
can land with no runtime and no ABI commitment (DECISIONS.md E227.5).  This
commit drops `1100`'s "not yet implemented" scaffold (E227.9): from here on
every semantic is emitted.

`emitCheckForSemantic` gains the two semantics' cases.  Each check that
fails reaches a violation block: inline, one per check, calling the
predicate-false entry point and then continuing (`observe`) or not
(`enforce`, whose entry points are `noreturn`); or, for `enforce` without
exceptions, a block shared per function and contract kind.  A predicate
that throws is caught by `1100`'s catch-all `try`, whose handler now calls
the exception-raised entry point while the exception is live, so the
handler can see it through `std::current_exception`.

Three things a reviewer should look at:

**The violation object is a constant, built once and shared.**
`BuildContractViolationInfo` asks the AST for the `UnnamedGlobalConstantDecl`
describing the violation -- source location, kind, semantic -- and
`FinishViolationInfo` patches the descriptor-table pointer into field 0.
The patching is what it looks like: the constant is rebuilt with one
operand replaced, because the table it must point at is not known when the
AST builds the object.  Sharing matters -- a contract in a hot function
otherwise costs a fresh global per evaluation site.

**The entry point's name carries the kind, the semantic and the detection
mode** (`GetCxaEntryPointName`, `EmitCxaContractViolationCall`), so the
runtime needs no switch and an `enforce` entry point can be declared
`noreturn`.  Its one argument is the violation object, whose first field
points at a per-TU descriptor table (`getOrCreateDescriptorTable`) saying
which fields follow; `emitContractDataBlock` extends it on the stack only
when a label adds facets, which nothing does before `4200-p3400-core`.

**Enforce blocks are shared per function and kind, not per contract.**
Without exceptions an enforced violation always terminates, so every
`enforce` check of one contract kind branches to one block
(`SharedEnforceBlock`, emitted by `FinishFunction` if used), which feeds the
violation object in through a PHI.  The block is keyed by contract kind
rather than hardcoded: a function with a precondition and a postcondition
reports each as its own kind through one block each.

The IR tests that check a handler call, or that use the default semantic,
are here: `post-noreturn-body.cpp` (the epilogue `1100` emits, checked with
the default semantic), `codegen-debug-info.cpp`,
`contract-check-unlikely-codegen.cpp`, `dtor-contracts-base-alias.cpp`,
`coroutine-pre-exn-slot-codegen.cpp`, the PCH and module round trips that
compile code (`pch-checked-contract.cpp`, `pch-contract-predicate-can-throw.cpp`,
`module-pcm-codegen-semantic.cpp`).  The run tests are `1180-p2900-base-tests`'s.

**What a later paper adds to a violation call is a field, not a
parameter.**  `EmitCxaContractViolationCall` takes the kind, the semantic,
the detection mode and the data block, and a `ContractViolationCallExtras`
that each paper extends (P3098's `post_capture`, `4000-p3098`), as
`ContractStmtParts` is extended (DECISIONS.md E247).  The `_noexcept`
suffix of P4298's entry points follows from the semantic itself and is
`4800-p4298`'s.  `getOrCreateDescriptorTable` takes a name and the extra
fields' identifiers, which a label's facets supply (`4260`), and
`emitContractDataBlock` hands the entry point the global block unless a
later paper extends a stack copy of it.

## Compile gap
Needs `1100-p2900-base-codegen` for the emission path, the catch-all `try`
and the shared trap block, and `1000-p2900-base-basic` for the detection
modes.  Both precede it.

**Drops `1100`'s scaffold** (the "not yet implemented" rejection of
`observe` and `enforce`, and the two lines it rewrites in
`emitCheckForSemantic`); this commit's own lines are what replace it.

**The violation handler it calls does not exist yet.**
`EmitCxaContractViolationCall` emits a call to the `__cxa_` entry point
that `2200-libcontracts` provides; IR tests need nothing, but a program
linking contracts here links only against a stub definition of that entry
point, which `2200-libcontracts` replaces with the real runtime (DECISIONS.md
E227.4 moves the entry points to libc++abi, in the same PR as this commit;
until that work exists the stub stands in).  The declaration side needs
nothing -- CodeGen emits the prototype itself.

`getOrCreateDescriptorTable` takes a `HasLocalHandler` parameter that is
always `false` here.  The `true` path is P3400's local violation handler,
`4260-p3400-facet-local-violation-handler`; the parameter is present from
the start because threading it through later would touch every caller.

## Contents
- clang/lib/CodeGen/CGContracts.cpp : @PredicateFailed:0, @ContractEmissionStyle:1, @ExceptionRaised, @CurrentContractInfo:1, @SharedEnforceBlock, /SharedEnforceBlock\(\) = default/, @BasicBlock, @BasicBlock:1, @Constant, @BuildContractViolationInfo, @emitContractDataBlock, /^    case Enforce: \{$/, /^      return ContractEmissionStyle::Inline;$/, /^    case ContractEmissionStyle::Inline:$/, /^  \/\/ The violation's data block, with the basic descriptor\-table pointer$/, /^  CCInfo\.ViolationInfoGV = ViolationInfo;$/, /^      if \(isEnforcingContractSemantic\(Semantic\) \|\|$/, /^  if \(Style == ContractEmissionStyle::Shared && Semantic == Enforce\) \{$/, /^  \/\/ If we're creating a trap, the violation block will be created once for the$/, /^\/\/ Map \(kind, semantic, mode\) to the entry point name string\.$/, @GetCxaEntryPointName:2, /^  const char \*SemStr;$/, /^    llvm_unreachable\("bad semantic for cxa entry point"\);$/, /^  return Name;$/, /^  \/\/ One shared enforce block per kind of written contract \(Pre\/Post\/Assert\),$/, /^  SharedEnforceBlock &GetSharedEnforceBlock\(CodeGenFunction &CGF,$/, /^\/\/\/ Build the per\-assertion data block the runtime walks, and return the$/, /^  return BasicBlock;$/, /^void CodeGenFunction::EmitCxaContractViolationCall\($/, /^  std::string EntryName = GetCxaEntryPointName\(Kind, Semantic, Mode, Extras\);$/
- clang/lib/CodeGen/CodeGenFunction.cpp : #3:0
- clang/lib/CodeGen/CodeGenFunction.h : /^  llvm::BasicBlock \*GetSharedContractViolationEnforceBlock\(ContractKind Kind,$/, /^\/\/\/ What a contract\-violation report tells the runtime beyond the kind, the$/, #1:2, /^  void EmitCxaContractViolationCall\(ContractKind Kind,$/
- clang/test/Contracts/module-pcm-codegen-semantic.cpp : *
- clang/test/Contracts/codegen-debug-info.cpp : *
- clang/test/Contracts/contract-check-unlikely-codegen.cpp : *
- clang/test/Contracts/post-noreturn-body.cpp : #0:0, #0:2, @int_loop, @void_loop, @named_loop, @int_throw, @int_noreturn_call, @int_unreachable, @ref_throw, @a, @small_throw, @Big, @big_throw, @complex_throw, @flow_off, @small_die, @big_die, @pre_post, @assert_loop, @one_path:0, @call_lambda
- clang/test/Contracts/dtor-contracts-base-alias.cpp : *
- clang/test/Contracts/pch-checked-contract.cpp : *
- clang/test/Contracts/pch-contract-predicate-can-throw.cpp : *
- clang/test/Contracts/coroutine-pre-exn-slot-codegen.cpp : *
- clang/test/Contracts/contract-assert-lambda-cleanups.cpp : #0
- clang/test/Contracts/contract-lambda-declaration-gc.cpp : #0
- clang/test/Contracts/predicate-lambda-pack-capture.cpp : #0
- clang/test/Contracts/stmt-expr-local-generic-lambda.cpp : #0
- clang/test/Contracts/stmt-expr-local-lambda-deduced-post.cpp : #0
- clang/test/Contracts/module-predicate-text-source-deleted.cpp : *
- clang/test/Contracts/generic-lambda-result-capture-in-lambda-post-codegen.cpp : *
- clang/test/Contracts/result-name-copy-capture-deduced-codegen.cpp : *
- clang/test/Contracts/result-name-copy-capture-deduced-template-codegen.cpp : *
- clang/test/Contracts/definition-omits-lambda-predicate-codegen.cpp : *
- clang/test/Contracts/astimporter-contracts-codegen.cpp : *
- clang/test/Contracts/module-gmf-header-lambda-predicate-codegen.cpp : *
- clang/test/Contracts/matrix-notional-codegen-enforce*.cpp : *
- clang/test/Contracts/matrix-notional-codegen-O2-enforce*.cpp : *
- clang/test/Contracts/matrix-notional-codegen-observe*.cpp : *
- clang/test/Contracts/matrix-notional-codegen-O2-observe*.cpp : *
- clang/test/Contracts/braced-init-narrowing-contract-codegen.cpp : *
- clang/test/Contracts/constexpr-dtor-contracts-constant-destruction-codegen.cpp : *
