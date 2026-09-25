# CLANG-35: `<contracts.h>` has no constants for evaluation semantics 5-7

**Kind:** defect
**Status:** Open -- found 2026-09-25 (review round #12, clang-review-10h CH-14)
**Affects:** C code that inspects `stdc_contract_violation_semantic()` for a
violation raised under `assume`, `noexcept_observe` or `noexcept_enforce`
**Workaround:** compare against the literal values 5, 6, 7
**GCC:** has the same defect

## Symptom

`<contracts.h>` names semantics 1-4 (`STDC_CONTRACT_IGNORE` ...
`STDC_CONTRACT_QUICK_ENFORCE`) but not 5 (assume), 6 (noexcept_observe) or 7
(noexcept_enforce).  Those values reach a C handler shared with C++ code:
[`contracts-h-semantic-constants-handler.c`](contracts-h-semantic-constants-handler.c)
linked with
[`contracts-h-semantic-constants-main.cpp`](contracts-h-semantic-constants-main.cpp)
built at `-fcontracts-p4298 -fcontract-evaluation-semantic=noexcept_observe`
prints `C handler semantic=6`.

The review also noted that the header declares `__c_contract_check_enforce`
and `__c_contract_check_observe` but not `__c_contract_check_noexcept`.  That
has no effect: the header declares the two helpers Clang's C codegen emits,
and nothing emits or calls the noexcept one from C (its only callers are in
`libcxx/src/contracts_abi.cpp`, which declares it through
`libcxx/include/__contracts/abi.h`).  Adding the declaration would be for
symmetry only.

## Cause

`clang/lib/Headers/contracts.h`, the "Evaluation semantic constants" block
stops at `STDC_CONTRACT_QUICK_ENFORCE 0x04`.  The names for 5-7 are not fixed
by D4299; the watch test assumes `STDC_CONTRACT_ASSUME`,
`STDC_CONTRACT_NOEXCEPT_OBSERVE` and `STDC_CONTRACT_NOEXCEPT_ENFORCE`,
following the existing pattern, and must follow whatever names are chosen.

## Watch test

`clang/test/Contracts/OpenBugs/contracts-h-semantic-constants.c` (XFAIL),
mirrored in the GCC fork, where it fails the same way.
