---
id: 1165-p2900-base-libcxxabi
subject: '[libc++abi][contracts][P2900] the contract-violation runtime'
depends: [1160-p2900-base-libcxx]
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
The runtime half of the Itanium C++ Contracts ABI
(https://github.com/notadragon/efcs_contracts-abi-specification): the entry
points the compiler calls when a contract assertion is violated, the
dispatch to the contract-violation handler, and the default handler.  It is
compiled into libc++abi (`cxa_contracts.cpp`), LLVM's C++ ABI library, from
one implementation in `libcxx/src/support/contracts_runtime.ipp`, which
libc++ compiles itself when it is built on another ABI library, as it does
for `operator new` (DECISIONS.md E260 (a)).  Adapted from Eric Fiselier's
implementation.

**libc++abi never calls up into libc++.**  The dispatch and the default
handler live together in libc++abi, which matters for static links and for
Mach-O's two-level namespace.  `std::contracts::contract_violation`'s
accessors (inline, in `<contracts>`) and
`invoke_default_contract_violation_handler` (libc++) call down into it
through `__cxa_find_field` and `__contract_invoke_default_handler`.

**The entry points and what each one does.**  Every entry point takes the
head of a chain of data blocks.  The specialized ones,
`__cxa_contract_violation_{pre,post,assert}_{observe,enforce}_{pf,ex}` and
their `_noexcept` forms, know the kind, the semantic and the detection mode
from their names and prepend an override block carrying them, so the first
block that has a field provides it; the universal ones,
`__cxa_contract_violation` and `__cxa_contract_violation_noexcept`, read
them from the chain.  All are exported, including those no compiler calls
yet (E262 (a)); only P2900's three kinds are named here, and later kinds are
added by their papers (E261 (a)).  After the handler returns, `enforce`
terminates the program with `std::abort()`, which a `std::terminate`
handler does not affect; a `quick_enforce` violation that reaches a
universal entry point traps without calling the handler at all (E265 (a)).
At a `_noexcept` entry point a handler that exits via an exception
terminates the program through `std::terminate`, with the exception still
active.  No field records the evaluation exception: a handler runs inside
the catch, where `std::current_exception()` is the exception (E264 (b);
P3819R0 removed `contract_violation::evaluation_exception()`).

**How the runtime finds a user's handler.**  The compiler emits a C-linkage
alias, `__handle_contract_violation`, for a definition of
`::handle_contract_violation` (E267 (a); `1170-p2900-base-codegen-handler`).
On ELF the runtime refers to it weakly and calls the default handler when
the program does not define it.  Mach-O's two-level namespace cannot express
that, so there libc++abi exports a weak default definition the program's
strong one overrides, as for `operator new`.  On Windows (MinGW, Windows
Itanium) neither works across a DLL boundary, and the default handler is
always used, with a FIXME and the libc++abi tests marked XFAIL there (E266
(a)).

**The default handler's text** is "`file:line: kind(comment) failed`", or
"`exited via exception`" when the predicate's evaluation exited via an
exception, with the location parts and the comment that the violation
leaves empty left out (E263 (a)).

The tests (`libcxxabi/test/contracts/`) build the data block chains by hand,
as the specification lays them out, so they test the runtime without a
compiler that supports contracts: the chain walk, each entry point's kind,
semantic and mode, the default handler's text, termination after an
enforced violation, the universal entry points' semantic, a throwing
handler at an entry point with and without the noexcept barrier.  Apple's
re-export list is `libcxxabi/lib/contracts.exp`.

## Compile gap
Needs `1160-p2900-base-libcxx` for `<__contracts/abi.h>`, the wire format
the two sides agree on, which precedes it: the two are one pull request
(S6a, DECISIONS.md E269 (a)), libc++ first.  No compiler change is needed:
the tests call the entry points directly.

Nothing reaches the runtime from compiled code yet -- the compiler rejects
`observe` and `enforce` until `1170-p2900-base-codegen-handler` -- so this
is the half of S6 reviewable on its own by the runtimes' reviewers.

`libc++.so`'s ABI list (x86_64 Linux) records the runtime symbols libc++
now refers to in libc++abi; the other platforms' lists are owed (they cannot
be generated on this host).

## Contents
- libcxxabi/src/cxa_contracts.cpp : *
- libcxxabi/src/CMakeLists.txt : *
- libcxxabi/test/contracts/*.cpp : *
- libcxxabi/test/contracts/support.h : *
- libcxx/src/CMakeLists.txt : /^  support\/contracts_runtime\.ipp$/
- libcxxabi/lib/contracts.exp : /^# The contract\-violation runtime of the Itanium/, /^___cxa_find_field$/, /^___contract_invoke_default_handler$/, /^___handle_contract_violation$/, /^___cxa_contract_violation(_noexcept)?$/, /^___cxa_contract_violation_(pre|post|assert)_(observe|enforce)_(pf|ex)(_noexcept)?$/
- libcxx/src/support/contracts_runtime.ipp : /^\/\/ \-\*\- C\+\+ \-\*\-$/, /^using namespace __cxxabiv1;$/, /^\/\/ Chain walking$/, /^\/\/ The runtime's own helpers\.$/, /^\/\/ The value of a string field, or nullptr if the chain has no such field or$/, /^\/\/ std::contracts::contract_violation holds nothing but the chain pointer, so$/, /^\/\/ A specialized entry point knows the assertion kind, evaluation semantic and$/, /^\/\/ The override block's descriptor table, laid out by hand with the padding$/, /^static_assert\(offsetof\(override_descriptor_t, data\) % alignof\(__cxa_descriptor_data_t\) == 0 \&\&$/, /^constexpr override_descriptor_t override_descriptor = \{$/, /^\/\/ Mach\-O's two\-level namespace cannot express a reference to a symbol that$/, /^extern "C" __attribute__\(\(__weak__\)\) void __handle_contract_violation\(const void\* violation\);$/, /^\/\/ The dispatch\.$/, /^\/\/ Dispatch under the noexcept barrier: a handler that exits via an exception$/, /^template <bool IsNoexcept>$/, /^\/\/ The semantic a universal entry point reads from the chain\.  A quick_enforce$/, /^\/\/ Entry points$/, /^extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_noexcept\(void\* data\) noexcept \{$/, /^CONTRACT_VIOLATION_ENTRY_POINTS\(pre, CXA_AK_PRE\)$/, /^\/\/ Call the contract\-violation handler: the program's replacement if it has$/, /^#if defined\(_WIN32\)$/, /^\/\/ Dispatch a violation to the handler, and terminate the program when the$/, @dispatch:2, /^\/\/ The name of an assertion kind as the diagnostic writes it, or nullptr for$/, @kind_name:5, @find_report:1, /^\/\/ The diagnostic is "file:line: kind\(comment\) failed", or "exited via$/, /^  const char\* file = "";$/, /^  std::fputc\('\\n', stderr\);$/
- libcxx/src/contracts.cpp : /^\/\/ When libc\+\+ is not built on libc\+\+abi, nothing else provides the runtime, so$/
