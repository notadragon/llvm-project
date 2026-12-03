---
id: 2200-libcontracts
subject: 'libcontracts: add the contract-violation runtime library'
depends: []
regenerates: [libcxx-ftm]
fixes: []
---

## Rationale
`libcontracts`: the runtime the compiler's violation path actually calls,
and the ABI the two sides agree on.

Everything before this commit emits a call to `__cxa_contract_violation*`
and stops there.  This is the other end of that call -- a small C library,
built as a runtime alongside the others, that receives a violation and
dispatches it to a handler.

**The ABI is the substance, not the code.**  A violation is passed as a
chain of `__cxa_contract_data_block`s, each carrying a descriptor table
naming which fields it holds; `__cxa_find_field` walks the chain looking
for a field id.  That indirection is what makes the ABI extensible without
a version bump: a producer that knows about a field emits it, a consumer
that does not skips it, and neither has to have been compiled against the
other's idea of the layout.  P3099's message, P3400's labels and P4301's
report are all later additions that need no change here because of it.

**It is C, and deliberately so.**  The library is linked into C programs
by P4299 and into C++ programs by everything else, so it cannot depend on
the C++ runtime.  That is also why `libcontracts/` and
`libcxx/src/contracts_abi.cpp` both exist: the C++ side needs the same
facts, and cannot include a `libcontracts/` header from inside libc++.
`libcxx/include/__contracts/abi.h` is that second copy, and the two are
kept byte-identical by hand.  **Do not "fix" the duplication** -- they are
separate build units and the copy is the price.

**`libcontracts.map` is a cross-compiler contract.**  The exported symbol
set and the `LIBCONTRACTS_1.0` version node have to match GCC's build of
the same library, because a program can be compiled by one compiler and
linked against the other's runtime.  The comment at the top of the file
says so, and its glob patterns are what let the per-paper entry points
be added later without editing it again.

`clang/lib/Headers/contracts.h` and `stdcontracts.h` are the freestanding
declarations a translation unit gets without libc++; `Gnu.cpp`, and the
Darwin, MinGW, bare-metal and MSVC linkers alike, are the driver knowing to
link the library (`tools::needsContractsRuntime` decides when; it and
`tools::linksCxxOrUnknownInput` are defined here, on top of
`1010-p2900-base-driver`'s `tools::wantsCxxContracts`) -- and,
paired with libstdc++, its C++ contracts runtime libstdc++exp as g++ does,
when the GCC installation has it -- and libc++'s
x86_64 Linux ABI list records the entry points it exports;
`CodeGenModule.cpp` is the compiler emitting the descriptor tables the chain
walk reads.

## Compile gap
None inward that is not already satisfied: this commit is self-contained C
plus its build files, and `1150-p2900-base-codegen-handler` already emits
the calls it defines.

**It closes a gap rather than opening one.**
`1150-p2900-base-codegen-handler`,
`1160-p2900-base-libcxx` and `1180-p2900-base-tests` each record that they
need a stub definition of the `__cxa_` entry point; this is the commit that
replaces that stub.  `1180-p2900-base-tests` is the one whose tests go from
failing to passing at this point, because observing the handler is what
they do.

Later papers add entry points to this library -- P4299's
`__c_contract_check_*`, P3290's `stdc_handle_*` -- and each rides with its
own paper's commit.  The version script already names them by glob, so no
later commit reopens it.

## Contents
- clang/lib/CodeGen/CodeGenModule.cpp : #8
- clang/lib/Driver/ToolChains/Gnu.cpp : *
- clang/lib/Driver/ToolChains/CommonArgs.cpp : /^bool tools::linksCxxOrUnknownInput\(const Action &A\) \{$/, /^bool tools::needsContractsRuntime\(const ToolChain &TC, const JobAction &JA,$/, @needsContractsRuntime:3
- clang/include/clang/Driver/CommonArgs.h : /^\/\/\/ Whether the inputs of action A, followed down to the source files, include$/
- clang/lib/Headers/CMakeLists.txt : *
- clang/lib/Headers/contracts.h : #0, #0:0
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
- runtimes/CMakeLists.txt : *
- clang/test/Contracts/contract-violation-user-ctor.cpp : *
- clang/test/Contracts/default-handler-manual-mode.cpp : *
- clang/test/Contracts/ftm-replaceable-handler.cpp : *
- clang/test/Contracts/ftm-without-contracts.cpp : *
- clang/test/Contracts/Runnable/handler-in-linkage-spec.cpp : *
- clang/test/Contracts/libcxx-contracts-below-cxx20.cpp : *
- clang/test/Contracts/p3400-rethrow-bypass-handler-precondition.cpp : *
- clang/test/Contracts/libcxx-linker-script-libcontracts.cpp : *
- clang/test/Contracts/Runnable/trampoline-handler-convertible-result.cpp : *
- clang/test/Contracts/Runnable/trampoline-handler-default-arg.cpp : *
- clang/test/Contracts/Runnable/trampoline-handler-explicit-object.cpp : *
- clang/test/Contracts/Runnable/trampoline-handler-member-template.cpp : *
- clang/lib/Driver/ToolChains/BareMetal.cpp : *
- clang/lib/Driver/ToolChains/Darwin.cpp : *
- clang/lib/Driver/ToolChains/MinGW.cpp : *
- clang/lib/Driver/ToolChains/MSVC.cpp : *
- clang/test/Contracts/contracts-runtime-link-toolchains.cpp : *
- clang/test/Contracts/libstdcxx-exp-link-driver.cpp : *
- clang/test/Contracts/Runnable/contracts-abi-header-crosscheck.cpp : *
- libcxx/lib/abi/x86_64-unknown-linux-gnu.libcxxabi.v1.stable.exceptions.nonew.abilist : *
- libcxx/utils/generate_feature_test_macro_components.py : #4
