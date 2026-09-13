---
id: 2200-libcontracts
subject: 'libcontracts: add the contract-violation runtime library'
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
- clang/lib/CodeGen/CodeGenModule.cpp : #4
- clang/lib/Driver/ToolChains/Gnu.cpp : *
- clang/lib/Headers/CMakeLists.txt : *
- clang/lib/Headers/contracts.h : *
- clang/lib/Headers/stdcontracts.h : *
- libcontracts/CMakeLists.txt : *
- libcontracts/accessors.c : *
- libcontracts/c_api.c : *
- libcontracts/contracts-abi.h : *
- libcontracts/dispatch.c : *
- libcontracts/libcontracts.map : *
- libcxx/include/__contracts/abi.h : *
- libcxx/src/contracts_abi.cpp : *
- libcxx/test/CMakeLists.txt : *
- llvm/CMakeLists.txt : *
- llvm/runtimes/CMakeLists.txt : *
- runtimes/CMakeLists.txt : *
