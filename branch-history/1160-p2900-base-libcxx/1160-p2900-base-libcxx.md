---
id: 1160-p2900-base-libcxx
subject: '[libc++][contracts][P2900] <contracts> and std::contracts::contract_violation'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
The library half of C++26 contracts: `<contracts>`,
`std::contracts::contract_violation`, the default violation handler in
`libcxx/src/contracts.cpp`, and everything needed for a new header to be a
real libc++ header.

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

**The feature-test macros are generated.**  Each is defined from C++20
(what `<contracts>` needs is `<source_location>`) under the language macro
that says the facility is there, since `-fcontracts` and the per-paper flags
reach dialects below C++26.  They are all here, with the generator's other
outputs, the papers' included: guarded on a language macro nothing
predefines yet, a paper's macro is inert until its commit.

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

**The violation handler's entry point is not here.**  `contracts.cpp`
defines the *default* handler and the `contract_violation` accessors; the
`__cxa_` entry point the compiler emits a call to, and the ABI header the
two sides agree on, are `2200-libcontracts`.  Standing alone, this links
only if that entry point is stubbed, and `2200-libcontracts` replaces the
stub.

`<contracts>`'s `contract_violation` here exposes the base accessors only.
P3099's `comment()`, P3400's label queries and P4301's `report()` are each
added by their own paper's commit, so the class grows over the series --
which is also why `libcxx/include/contracts` appears in five entries rather
than one.

**Behaviour trap:** with the entry point stubbed, a violated contract calls
a stub and returns.  Every `-fsyntax-only` test still passes, every
`Runnable` test still links, and a precondition that must terminate the
program silently does not.

## Contents
- clang/test/Contracts/default-handler-noexcept.cpp : *
- libcxx/include/CMakeLists.txt : #1, #3
- libcxx/include/contracts : /#ifndef _LIBCPP_CONTRACTS/, @char, @detection_mode, /__cxa_contract_data_block\* __chain_/, /^_LIBCPP_BEGIN_EXPLICIT_ABI_ANNOTATIONS$/, /^_LIBCPP_END_EXPLICIT_ABI_ANNOTATIONS$/, @__p4451:1, @contracts:0, @_LIBCPP_BEGIN_NAMESPACE_STD:0, @char:0, @__UINT16_TYPE__:0, @_LIBCPP_BEGIN_EXPLICIT_ABI_ANNOTATIONS:0, @contract_violation:0, @public:0, /^\/\/ Each extension's declarations follow, under the condition that makes them$/, @contracts:0, @contracts:4, @_LIBCPP_PUSH_MACROS:1, @char:0, @char:4, @__UINT16_TYPE__:0, @__UINT16_TYPE__:4, @contract_violation:0, @public:0, @public:3, @public:5, /^#endif \/\/ _LIBCPP_CONTRACTS$/, @_LIBCPP_BEGIN_NAMESPACE_STD:0, @_LIBCPP_BEGIN_NAMESPACE_STD:1, /^\/\/ No declaration of ::handle_contract_violation: no standard library header$/
- libcxx/include/module.modulemap.in : #1
- libcxx/include/source_location : *
- libcxx/include/version : *
- libcxx/utils/generate_feature_test_macro_components.py : *
- libcxx/docs/FeatureTestMacroTable.md : *
- libcxx/test/std/language.support/support.limits/support.limits.general/version.version.compile.pass.cpp : *
- libcxx/test/std/language.support/support.limits/support.limits.general/contracts.version.compile.pass.cpp : *
- libcxx/test/std/language.support/support.limits/support.limits.general/cassert.version.compile.pass.cpp : *
- libcxx/modules/CMakeLists.txt : *
- libcxx/modules/std.cppm.in : *
- libcxx/src/CMakeLists.txt : *
- libcxx/src/contracts.cpp : /^#include "\.\.\/include\/contracts"$/, @contracts, @__attribute__, @invoke_default_contract_violation_handler, @__contract_invoke_default_handler, /^void __default_violation_handler\(const contract_violation& violation\) \{$/, /^  \/\/ A location part or comment the violation leaves empty is left out$/, /^    default:$/, /^  std::fputc\('\\n', stderr\);$/, /^\} \/\/ end namespace$/, @namespace:0, @namespace:1
- libcxx/test/libcxx/module_std.gen.py : *
- libcxx/test/libcxx/transitive_includes/cxx26.csv : *
- libcxx/test/libcxx/transitive_includes/cxx29.csv : *
- libcxx/test/std/contracts/enums.compile.pass.cpp : *
- libcxx/test/std/contracts/violation_handler.pass.cpp : *
- libcxx/utils/libcxx/test/features/misc.py : *
- libcxx/utils/libcxx/test/params.py : *
- libcxx/modules/std/contracts.inc : /^\/\/ \-\*\- C\+\+ \-\*\-$/, /^  using std::contracts::invoke_default_contract_violation_handler;$/, /^\} \/\/ namespace std::contracts$/
- clang/test/Contracts/violation-handler-constexpr.cpp : *
