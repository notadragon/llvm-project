---
id: 2200-libcontracts
subject: 'libcontracts: add the contract-violation runtime library'
depends: []
regenerates: [libcxx-ftm]
fixes: []
---

## Rationale
`libcontracts`: the contract-violation runtime of a program that has no
libc++ -- a C program (P4299), and a C++ one Clang links with libstdc++ --
in C, with the same ABI as libc++abi's (`1165-p2900-base-libcxxabi`) and
GCC's build of the same library.

A C++ program linked with libc++ reaches the runtime in libc++abi, which
also provides the C interface for programs that mix C and C++ (DECISIONS.md
E268 D).  A program that links neither needs this: a C program, whose
compiler calls the same `__cxa_contract_violation*` entry points and the C
API (`stdc_*`, `__c_contract_check_*`), and Clang paired with libstdc++,
whose C++ contracts runtime (libstdc++exp) relies on it, as g++'s does.  One
program never links both: `tools::needsContractsRuntime` names
`-lcontracts` only for a link without libc++.

**It is C, and deliberately so.**  The library is linked into C programs,
so it cannot depend on the C++ runtime.  Its header,
`libcontracts/contracts-abi.h`, spells the ABI a second time beside
libc++'s `<__contracts/abi.h>`, since neither can include the other; the two
are kept identical by hand, and `contracts-abi-header-crosscheck.cpp`
prints every value and layout through each and compares.
`contracts-runtime-crosscheck.c` does the same for behaviour: one C object
reports the same violations linked against this library and against
libc++abi, and its handler must see the same thing.

**`libcontracts.map` is a cross-compiler contract.**  The exported symbol
set and the `LIBCONTRACTS_1.0` version node have to match GCC's build of
the same library, because a program can be compiled by one compiler and
linked against the other's runtime.  The comment at the top of the file
says so, and its glob patterns are what let the per-paper entry points
be added later without editing it again.

`clang/lib/Headers/contracts.h` and `stdcontracts.h` are the freestanding
declarations a C translation unit gets; `Gnu.cpp`, and the Darwin, MinGW,
bare-metal and MSVC linkers alike, are the driver knowing to link the
library (`tools::needsContractsRuntime` decides when; it and
`tools::linksCxxOrUnknownInput` are defined here, on top of
`1010-p2900-base-driver`'s `tools::wantsCxxContracts`) -- and, paired with
libstdc++, its C++ contracts runtime libstdc++exp as g++ does, when the GCC
installation has it.  The `contracts-libcontracts` lit feature marks the C
tests that link it.

## Compile gap
None inward that is not already satisfied: this commit is self-contained C
plus its build files and the driver's link decision, and
`1170-p2900-base-codegen-handler` already emits the calls it defines.
libc++ does not depend on it; the runtimes build gets it only when
`LLVM_ENABLE_RUNTIMES` names it.

Later papers add entry points to this library -- P4299's
`__c_contract_check_*`, P3290's `stdc_handle_*` -- and each rides with its
own paper's commit.  The version script already names them by glob, so no
later commit reopens it.

## Contents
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
- llvm/CMakeLists.txt : *
- runtimes/CMakeLists.txt : *
- clang/test/Contracts/contract-violation-user-ctor.cpp : *
- clang/test/Contracts/default-handler-manual-mode.cpp : *
- clang/test/Contracts/ftm-replaceable-handler.cpp : *
- clang/test/Contracts/ftm-without-contracts.cpp : *
- clang/test/Contracts/Runnable/handler-in-linkage-spec.cpp : *
- clang/test/Contracts/libcxx-contracts-below-cxx20.cpp : *
- clang/test/Contracts/p3400-rethrow-bypass-handler-precondition.cpp : *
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
- libcxx/utils/generate_feature_test_macro_components.py : #4
- clang/test/Contracts/Runnable/contracts-runtime-crosscheck.c : *
- clang/test/Contracts/lit.local.cfg : /^if os\.path\.exists\(os\.path\.join\(_libcxx_libdir, "libcontracts\.so"\)\):$/
