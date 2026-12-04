---
id: 1160-p2900-base-libcxx
subject: '[libc++][contracts][P2900] <contracts> and std::contracts::contract_violation'
depends: []
regenerates: [libcxx-ftm]
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
The library half of C++26 contracts: `<contracts>`,
`std::contracts::contract_violation`, `<__contracts/abi.h>` -- the wire
format of the Itanium C++ Contracts ABI, which the compiler, libc++ and the
runtime agree on -- and everything needed for a new header to be a real
libc++ header.

"Everything needed" is most of the file count and is not boilerplate.  A
header that is not registered in `include/CMakeLists.txt`, the
`module.modulemap.in`, the `std` module's source list, the transitive-include
CSVs and the generated-test scripts is a header the suite silently does not
test, and the failure is silence rather than an error.  Two of them are
easy to miss and both are load-bearing here: `contracts.inc` must be in
`LIBCXX_MODULE_STD_SOURCES` or `import std;` exports no contracts entities
at all, and `assert.h` is a header this commit ADDS, so it needs the same
registration every other libc++ header has.  That is why the file list is
long.

Three things worth a reviewer's attention:

**`source_location::__create_from_pointer` is a hack and is labelled one.**
`contract_violation` has to hand back a `std::source_location` built from
the ABI's own layout-compatible struct, and there is no supported way to do
that.  The comment says as much.  It is here rather than in a refactoring
band because it is an accommodation the base facility needs, not a
restructuring -- GCC's `2600-refactoring-after-libcontracts` has no
counterpart on this side for exactly that reason.

**`assert.h` deliberately has no include guard.**  It is the P3290
integration point: `assert` has to be redefinable according to the current
`NDEBUG` on every inclusion, which is what the C standard requires of
`<assert.h>` and what an include guard would break.  It `#include_next`s
the C library's version first, when there is one, so the integration
redefines a definition that is already in place; `<cassert>` includes it.

**`__cpp_lib_contracts` is generated.**  The generator's table entry
changes from "unimplemented" to defined from C++20 (what `<contracts>`
needs is `<source_location>`) under `__cpp_contracts`, since `-fcontracts`
reaches dialects below C++26, and `<version>`, the version tests and
`FeatureTestMacroTable.md` are the generator's output for this commit.
Each later paper adds its own macro to the table and reruns the generator
in its own commit.

**The test-suite parameter is two separate concepts and keeping them
separate was the bug fix.**  `use-contracts` means "compile the whole suite
with contracts enforced"; the `contracts` *feature*, probed independently
in `features/misc.py`, means "this compiler supports contracts".  Bundling
them meant that turning the suite-wide flags off also skipped the only two
tests that exercise `<contracts>`.  Both comments in `params.py` exist to
stop that being re-merged.

## Compile gap
Needs `1000-p2900-base-basic` for the semantic enumeration the library
mirrors, and is compiled by a compiler that already has
`1100-p2900-base-codegen`; both precede it.

**The runtime is the next commit's.**  `contract_violation`'s accessors call
`__cxa_find_field` and `invoke_default_contract_violation_handler` calls
`__contract_invoke_default_handler`, which `1165-p2900-base-libcxxabi`
defines in libc++abi; the two commits are one pull request (S6a,
DECISIONS.md E269 (a)), and only its end has to build.  `<__contracts/abi.h>`
names only P2900's kinds, semantics and fields, and P2900's entry points;
each later paper adds its own.  The run test of the handler
(`violation_handler.pass.cpp`) needs `observe` code generation and is
`1180-p2900-base-tests`'s, and the two Clang tests that compile against
`<contracts>` (`default-handler-noexcept.cpp`,
`violation-handler-constexpr.cpp`) need the `contracts-libcxx` lit feature,
so they are `1170-p2900-base-codegen-handler`'s, where it is probed.

`<contracts>`'s `contract_violation` here exposes the base accessors only.
P3099's `comment()`, P3400's label queries and P4301's `report()` are each
added by their own paper's commit, so the class grows over the series --
which is also why `libcxx/include/contracts` appears in five entries rather
than one.

## Contents
- libcxx/include/CMakeLists.txt : #1, #3
- libcxx/include/contracts : /#ifndef _LIBCPP_CONTRACTS/, @char, @detection_mode, /__cxa_contract_data_block\* __chain_/, /^_LIBCPP_BEGIN_EXPLICIT_ABI_ANNOTATIONS$/, /^_LIBCPP_END_EXPLICIT_ABI_ANNOTATIONS$/, @__p4451:1, @contracts:0, @_LIBCPP_BEGIN_NAMESPACE_STD:0, @char:0, @__UINT16_TYPE__:0, @_LIBCPP_BEGIN_EXPLICIT_ABI_ANNOTATIONS:0, @contract_violation:0, @public:0, /^\/\/ Each extension's declarations follow, under the condition that makes them$/, @contracts:0, @contracts:4, @_LIBCPP_PUSH_MACROS:1, @char:0, @char:4, @__UINT16_TYPE__:0, @__UINT16_TYPE__:4, @contract_violation:0, @public:0, @public:3, @public:5, /^#endif \/\/ _LIBCPP_CONTRACTS$/, @_LIBCPP_BEGIN_NAMESPACE_STD:0, @_LIBCPP_BEGIN_NAMESPACE_STD:1, /^\/\/ No declaration of ::handle_contract_violation: no standard library header$/
- libcxx/include/module.modulemap.in : #1
- libcxx/include/source_location : *
- libcxx/include/version : *
- libcxx/utils/generate_feature_test_macro_components.py : #2, #3:0
- libcxx/docs/FeatureTestMacroTable.md : *
- libcxx/test/std/language.support/support.limits/support.limits.general/version.version.compile.pass.cpp : *
- libcxx/test/std/language.support/support.limits/support.limits.general/contracts.version.compile.pass.cpp : *
- libcxx/modules/CMakeLists.txt : *
- libcxx/modules/std.cppm.in : *
- libcxx/test/libcxx/module_std.gen.py : *
- libcxx/test/libcxx/transitive_includes/cxx26.csv : *
- libcxx/test/libcxx/transitive_includes/cxx29.csv : *
- libcxx/test/std/contracts/enums.compile.pass.cpp : *
- libcxx/utils/libcxx/test/features/misc.py : *
- libcxx/utils/libcxx/test/params.py : *
- libcxx/modules/std/contracts.inc : /^\/\/ \-\*\- C\+\+ \-\*\-$/, /^  using std::contracts::invoke_default_contract_violation_handler;$/, /^\} \/\/ namespace std::contracts$/
- libcxx/src/CMakeLists.txt : /^  contracts\.cpp$/
- libcxx/lib/abi/x86_64-unknown-linux-gnu.libcxxabi.v1.stable.exceptions.nonew.abilist : #4:1, #5
- libcxx/include/__contracts/abi.h : /^\/\/ Part of the LLVM Project, under the Apache License v2\.0 with LLVM Exceptions\.$/, /^namespace __cxxabiv1 \{$/, /^\/\/ The source location of an assertion\.  This has the layout of the data$/, /^enum __cxa_detection_mode_t : __UINT8_TYPE__ \{$/, /^\/\/ Vendor IDs \(4 bits, packed into the descriptor table header\)\.$/, /^\/\/ Descriptor data entry\.  For a standard field \(ID < 0x40\), 'offset' is a$/, /^\/\/ Descriptor table: which fields a data block has and where to find them\.$/, /^\/\/ Data block: one node of the chain describing a violation\.  The runtime walks$/, /^\/\/ Chain walking: walks the chain head to tail, looking in each block's$/, /^\/\/ Typed convenience: the value of a scalar field\.$/, /^\/\/ Typed convenience: the address of a structured field\.$/, /^\/\/ The entry points the compiler calls, and the default handler\.  Each entry$/, /^\/\/ The default contract\-violation handler: prints a diagnostic for the$/, /^\/\/ The universal entry points: the kind, semantic and detection mode are read$/, /^_LIBCPP_CONTRACTS_ENTRY_POINTS\(pre\)$/, /^\/\/ The ABI encodings of the std::contracts enumerations\.  Each has fixed$/, /^\}; \/\/ __cxa_assertion_kind_t$/, /^enum __cxa_evaluation_semantic_t : __UINT8_TYPE__ \{$/, /^\}; \/\/ __cxa_evaluation_semantic_t$/, /^\/\/ Field IDs\.  Each ID identifies both a logical field and its encoding; the$/, /^  \/\/ Extended fields \(>= 0x40\): a direct pointer, not an offset\.$/, /^\} \/\/ extern "C"$/
- libcxx/src/contracts.cpp : /^\/\/ Part of the LLVM Project, under the Apache License v2\.0 with LLVM Exceptions\.$/, /^using namespace std::contracts;$/, /^void std::contracts::invoke_default_contract_violation_handler\(const contract_violation\& violation\) noexcept \{$/
