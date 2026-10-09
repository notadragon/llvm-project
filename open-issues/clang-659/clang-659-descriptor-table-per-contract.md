# CLANG-659: one contract descriptor table per contract, not per TU

**Kind:** defect.  **Found:** 2026-10-09, M13-Clang, working CLANG-241.

`getOrCreateDescriptorTable` (`clang/lib/CodeGen/CGContracts.cpp`) is meant
to emit each descriptor table (`__clang_contract_desc_basic`, `_label`,
`_query`, `_full`) once per translation unit: it looks the name up in the
module and returns what it finds.  But the tables have internal linkage, and
`llvm::Module::getGlobalVariable(Name)` skips internal globals unless asked
not to, so the lookup never succeeds and every call emits another identical
table, renamed `.1`, `.2`, ... by the module.  Every contract check carries
its own copy, and a dynamically selected one a copy per dispatch arm (whose
patched data blocks, CLANG-241, are duplicated the same way).

Behaviour is unaffected -- each copy is complete and correct -- but the
object file grows by one table (32 bytes for the basic table on x86_64)
per contract.

## Reproducer

```c++
void f(int x) pre(x > 0) {}
void g(int x) pre(x > 1) {}
```

`clang -cc1 -std=c++26 -fcontracts -emit-llvm` emits
`@__clang_contract_desc_basic` and `@__clang_contract_desc_basic.6`.

## Watch test

`clang/test/Contracts/OpenBugs/contract-descriptor-table-per-tu.cpp`.
