# CLANG-534: libc++ advertises `__cpp_lib_assert_can_use_contracts` below C++26 but does not integrate `assert`

**Kind:** defect (wrong code: advertised feature missing)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-d-8)
**Affects:** libc++ with `-fcontracts-p3290` and `-std=c++20` or `-std=c++23`;
`assert` under `__STDC_WANT_ASSERT_USES_CONTRACTS__`
**Workaround:** compile as C++26
**GCC:** correct -- libstdc++ integrates `assert` from C++20 on

## Symptom

[`cassert_cxx20.cpp`](cassert_cxx20.cpp), `-fcontracts-p3290`:

```
-std=c++20 / c++23:  __cpp_lib_assert_can_use_contracts=202606
                     a: ...:21: int main(): Assertion `zero == 1' failed.   (glibc assert)
-std=c++26:          __cpp_lib_assert_can_use_contracts=202606 / handler: kind=5
```

The feature-test macro promises the integration, but the violation never
reaches the contract-violation handler.

## Cause

`libcxx/include/__cassert/assert_contract.h` gates the whole integration on
`__cplusplus > 202302L`, while `libcxx/include/version` defines the macro on
`__clang_contracts_p3290` alone.  The integration needs only
`<source_location>`, so a C++20 floor (as in libstdc++ and `<version>`) is
enough.  Related: CLANG-416 (the macro is defined in two places).

## Watch test

`clang/test/Contracts/OpenBugs/cassert-integration-cxx20.cpp` (XFAIL),
mirrored in the GCC fork as an expected pass.
