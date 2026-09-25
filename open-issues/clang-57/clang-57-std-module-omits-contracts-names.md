# CLANG-57: The std module omits public std::contracts names

**Kind:** defect (missing exports)
**Status:** Open -- found 2026-09-25 (review round #12, F2-clang10fj#115)
**Affects:** `import std;` users naming `evaluation_semantic_set`,
`violation_handled`, `is_nonthrowing` or the `handle_*_contract_violation`
functions
**Workaround:** `#include <contracts>`
**GCC:** exports them all (libstdc++ `std.cc`)

## Symptom

[`std-module-contracts-names.cpp`](std-module-contracts-names.cpp), against a
std.pcm precompiled from the installed `std.cppm`:

```
error: missing '#include <contracts>'; 'evaluation_semantic_set' must be declared before it is used
error: missing '#include <contracts>'; 'violation_handled' must be declared before it is used
error: missing '#include <contracts>'; 'is_nonthrowing' must be declared before it is used
error: missing '#include <contracts>'; 'handle_observed_contract_violation' must be declared before it is used
```

## Cause

`libcxx/modules/std/contracts.inc` exports only `contract_violation`,
`invoke_default_contract_violation_handler`, `evaluation_semantic`,
`assertion_kind` and `detection_mode` from `std::contracts` (plus the labels
block).  The names declared in `libcxx/include/contracts` --
`evaluation_semantic_set`, `violation_handled`, `is_nonthrowing`, and under
`__cpp_lib_contracts_api` `handle_observed_contract_violation`,
`handle_enforced_contract_violation` and
`handle_quick_enforced_contract_violation` (with their `nothrow_t` overloads)
-- are not exported.  The comment on the labels block narrates a past fix and
claims the export sweep is otherwise complete, which this falsifies.

## Watch test

`clang/test/Contracts/OpenBugs/std-module-contracts-names.cpp` (XFAIL; it
exports `std/contracts.inc` from the source tree through a small probe module
rather than building all of std).  Mirror:
`gcc/testsuite/g++.dg/modules/open-bug-std-module-contracts-names.C`, an
expected pass (in `g++.dg/modules` because `--compile-std-module` needs that
directory's harness).
