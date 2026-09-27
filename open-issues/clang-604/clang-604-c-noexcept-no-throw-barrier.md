# CLANG-604: A noexcept semantic in C lets a throwing handler's exception escape

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-27 (fixing CLANG-477)
**Affects:** C compiled with `-fexceptions -fcontracts-p4299
-fcontracts-p4298` and a `noexcept_observe`/`noexcept_enforce` semantic,
linked with a C++ violation handler that throws
**Workaround:** a handler that does not throw
**GCC:** correct -- `std::terminate` (its C front end calls
`__c_contract_check_noexcept`, which dispatches through the C++ runtime's
terminate-on-throw barrier)

## Symptom

[`f.c`](f.c) compiled as C with `-fexceptions -fcontracts-p4299
-fcontracts-p4298 -fcontract-evaluation-semantic=noexcept_observe`, linked
with [`main.cpp`](main.cpp), whose handler throws: the exception reaches the
C++ caller's `catch` ("caught: exception escaped a noexcept semantic", exit
0).  With GCC the program terminates.

## Cause

C code generation reports a noexcept semantic through the C runtime's
`__dispatch_with_override_core` (`EmitCxaContractViolationCall`,
`clang/lib/CodeGen/CGContracts.cpp`): the named `_noexcept` entry points live
in the C++ runtime, and `__dispatch_with_override_core` is the exported entry
that takes the semantic.  It calls `__contract_dispatch_core`, not the C++
runtime's barrier-wrapped `__contract_dispatch_core_noexcept`.

Fix direction: either (a) add a C-callable data-block entry point that takes
the kind, semantic and mode and dispatches through
`__contract_dispatch_core_noexcept` when it is linked (as
`__c_contract_check_noexcept` does) -- a new symbol in both runtimes'
`libcontracts.map` and the contracts ABI -- or (b) have C code generation
call `__c_contract_check_noexcept`, passing the comment, file, function and
line strings instead of a data block.

## Watch test

`clang/test/Contracts/OpenBugs/c-noexcept-semantic-throwing-handler.cpp`
(XFAIL; `split-file`, a C and a C++ translation unit).  No GCC mirror: a
mixed C/C++ link does not fit a DejaGnu test.
