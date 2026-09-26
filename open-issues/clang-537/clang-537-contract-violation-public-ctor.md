# CLANG-537: `std::contracts::contract_violation` has a public constructor

**Kind:** divergence (from the standard; accepts-invalid, low)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-d-12)
**Affects:** `-fcontracts`; user code constructing a `contract_violation`
**Workaround:** none needed (do not construct one)
**GCC:** has the same divergence (libstdc++ `std/contracts`)

## Symptom

[`contract_violation_user_ctor.cpp`](contract_violation_user_ctor.cpp): `std::contracts::contract_violation v(nullptr);` compiles, and
passing it to `invoke_default_contract_violation_handler` prints
`:0:  exited via exception`.  [support.contract.violation]: the class has "no user-accessible
constructor".

## Cause

`libcxx/include/contracts` declares a public
`explicit contract_violation(const __cxa_contract_data_block*)`, the
ABI-chain constructor used by the runtime.  Fix: make it private and
befriend the internal constructors, or add an uglified tag parameter.

## Watch test

`clang/test/Contracts/OpenBugs/contract-violation-user-ctor.cpp` (XFAIL),
mirrored in the GCC fork.
