# CLANG-536: libc++ does not define `__cpp_lib_replaceable_contract_violation_handler`

**Kind:** defect (missing feature-test macro)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-d-10)
**Affects:** libc++ with `-fcontracts`; `<version>` and `<contracts>`
**Workaround:** none (test `__cpp_contracts` instead)
**GCC:** correct -- libstdc++ defines it as `202603L`

## Symptom

[`ftm_replaceable_handler.cpp`](ftm_replaceable_handler.cpp),
`-std=c++26 -fcontracts`:

```
Clang: __cpp_lib_replaceable_contract_violation_handler undefined
GCC:   __cpp_lib_replaceable_contract_violation_handler=202603
```

The draft ([version.syn], [support.limits.general]) requires it in
`<version>` and `<contracts>`: `202603L` if the violation handler is
replaceable, `0` otherwise.  libc++'s handler is replaceable.

## Cause

`libcxx/include/version` has no entry, and neither does
`libcxx/utils/generate_feature_test_macro_components.py`.  Fix: add it
through the generator (see CLANG-416), gated like libstdc++'s
(`__cpp_contracts` and an ELF target).

## Watch test

`clang/test/Contracts/OpenBugs/ftm-replaceable-handler.cpp` (XFAIL; checks
both headers), mirrored in the GCC fork as an expected pass.
