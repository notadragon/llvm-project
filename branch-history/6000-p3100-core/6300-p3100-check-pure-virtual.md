---
id: 6300-p3100-check-pure-virtual
subject: '[clang][contracts][P3100] implicit check: pure virtual call'
depends: [6000-p3100-core]
regenerates: []
fixes: []
---

## Rationale
A call that dispatches to a pure virtual function --
`ub:class.abstract.pure.virtual` -- as an implicit contract assertion.

**This check has no call site, and that is what makes it interesting.**  A
pure-virtual dispatch is an ordinary indirect call; only the runtime
object's current vtable knows the slot is pure, so there is nowhere in the
caller to emit a guard.  The semantic is instead resolved where the
**vtable** is emitted, at the method's declaring base class, and the
vtable slot's default value changes from `__cxa_pure_virtual` to a chosen
terminus.

The consequence is a configuration granularity unlike every other check in
this band: P3595's per-file, per-line and per-namespace matching selects
the terminus **per class**, not per call.  A reviewer expecting per-call
configuration will find it absent, and the comment in `CGContracts.cpp`
explains why it cannot exist.

The vtable slot stays a plain function pointer throughout; nothing about
the ABI changes.

The vtable slot is reached only by a dispatched call, so the terminus is
the `.indirect` leaf of `ub:class.abstract.pure.virtual`; a direct call in
the class's own constructor or destructor (`.direct`) is not checked.
Clang dispatches an unqualified call to a pure virtual function in its
class's constructor or destructor -- named or an operator -- where GCC
resolves it statically and checks it as `.direct`, so here it reaches the
terminus and is reported as `.indirect`; the tests pin that, and that the
constant evaluator rejects such a call to a constexpr pure virtual.

## Compile gap
Needs `6000-p3100-core` for semantic resolution and `2400-p3595` for the
configuration that selects the terminus; both precede it.

`CGVTables.cpp` is the vtable-emission side and is the only place outside
`CGContracts.cpp` this commit touches.

None outward.

**Behaviour trap:** with this commit absent the slot holds
`__cxa_pure_virtual` and a pure-virtual call terminates, which is the
pre-existing and perfectly reasonable behaviour -- so the absence looks
like a working program.  What is lost is the configurability, silently.

## Contents

- clang/lib/CodeGen/CGContracts.cpp : @StringRef
- clang/lib/CodeGen/CGVTables.cpp : *
- clang/lib/CodeGen/CodeGenModule.h : #1:1
- clang/test/Contracts/Runnable/p3100-function-route-enforce.cpp : *
- clang/test/Contracts/Runnable/p3100-function-route-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-function-route-quick.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-enforce.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-enforce.json : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-noexcept-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-noexcept-observe.json : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-observe.json : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-quick.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-quick.json : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-throw-noexcept.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-throw.cpp : *
- clang/test/Contracts/p3100-function-sanitize-semantic.cpp : *
- clang/test/Contracts/p3100-pure-virtual-split.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-direct-edges.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-direct-group.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-direct-operator.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-direct-split.cpp : *
- clang/test/Contracts/p3100-pure-virtual-direct-constexpr.cpp : *
- libcxxabi/lib/contracts.exp : /^___cxa_pure_virtual_/
- libcxx/src/support/contracts_runtime.ipp : /^\/\/ P3100: the pure\-virtual\-call termini\.  Each reports the generic implicit$/, /^extern "C" \[\[noreturn\]\] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_pure_virtual_enforce\(void\) \{$/, /^extern "C" \[\[noreturn\]\] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_pure_virtual_noexcept_enforce\(void\) noexcept \{$/, /^\/\/ Not std::terminate\(\), which would say "terminate called without an active$/, /^extern "C" \[\[noreturn\]\] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_pure_virtual_noexcept_observe\(void\) noexcept \{$/
- libcxx/include/__contracts/abi.h : /^\/\/ P3100: the pure\-virtual\-call termini\.  The compiler points a pure virtual's$/
