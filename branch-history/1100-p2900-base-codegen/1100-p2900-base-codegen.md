---
id: 1100-p2900-base-codegen
subject: '[clang][contracts] emit contract checks'
depends: []
regenerates: []
fixes: []
---

## Rationale

WRITE ME.  Why this commit exists as a unit, and what a reviewer should be
looking at.  Becomes the commit message body.

## Compile gap

WRITE ME.  The forward references this commit would need stubbed, and any
semantic trap that identifiers cannot show.

## Contents
- clang/lib/CodeGen/CGCall.cpp : *
- clang/lib/CodeGen/CGContracts.cpp : /CGContracts\.cpp - Emit LLVM Code/, @clang, @Enforce, @QuickEnforce, @Observe, @Ignore, @NoexceptEnforce, @NoexceptObserve, @PredicateFailed, @ExceptionRaised, @CodeGen, @ContractEmissionStyle, @T, @CurrentContractInfo, @SharedEnforceBlock, /SharedEnforceBlock\(\) = default/, @CreateTrap, @CreateTrapBlock, @SharedTrapBlock, /SharedTrapBlock\(\) = default/, @CGContractData, @CurContract, @CurrentContractRAII, @Create, @BasicBlock, @GetCxaEntryPointName, @getOrCreateDescriptorTable, @EmitCxaContractViolationCall, @FunctionCanThrow, @StmtCanThrow, @EmitContractStmt, @BuildContractCatchAllTry, @Constant, @BuildContractViolationInfo, @EmitContractStmtAsFullStmt, @emitContractDataBlock, @emitCheckForSemantic
- clang/lib/CodeGen/CGContracts.h : *
- clang/lib/CodeGen/CGDebugInfo.cpp : *
- clang/lib/CodeGen/CGDecl.cpp : *
- clang/lib/CodeGen/CGException.cpp : *
- clang/lib/CodeGen/CGStmt.cpp : #0, #1, #3
- clang/lib/CodeGen/CMakeLists.txt : *
- clang/lib/CodeGen/CodeGenFunction.cpp : #0, #1, #2, #3, #5, #7, #10
- clang/lib/CodeGen/CodeGenFunction.h : #0, #1, #2, #3, #4, #7, #8, #9
- clang/lib/CodeGen/CodeGenModule.cpp : #2, #3
- clang/lib/CodeGen/CodeGenModule.h : #2
- clang/test/Contracts/debug-info.cpp : *
- clang/test/Contracts/pure-virtual-dependent-predicate-codegen.cpp : *
