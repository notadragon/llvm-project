# CLANG-528: The libc++ default handler says "exited via exception" for every violation that is not predicate_false

**Kind:** defect (wrong diagnostic text)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-d-2)
**Affects:** libc++ default contract-violation handler; any violation whose
detection mode is `unspecified` (P3290 manual violations, sanitizer-routed
reports) -- and a default-constructed `contract_violation` (CLANG-537)
**Workaround:** install a replacement handler
**GCC:** correct -- libstdc++ prints `mode: unspecified`

## Symptom

[`default_handler_manual_mode.cpp`](default_handler_manual_mode.cpp),
`-fcontracts -fcontracts-p3290`, calls
`std::contracts::handle_observed_contract_violation("manual check")`:

```
Clang: default_handler_manual_mode.cpp:7: manual check exited via exception
GCC:   contract violation in function int main() at ...:7: manual check
       [assertion_kind: manual, semantic: observe, mode: unspecified, terminating: no]
```

Nothing was evaluated and nothing threw.

## Cause

`libcxx/src/contracts.cpp` `__default_violation_handler` tests only
`detection_mode() == predicate_false` and prints "exited via exception" in
every other case.  It should switch on all three `detection_mode` values and
print no mode phrase for `unspecified`.

## Watch test

`clang/test/Contracts/OpenBugs/default-handler-manual-mode.cpp` (XFAIL),
mirrored in the GCC fork as an expected pass.
