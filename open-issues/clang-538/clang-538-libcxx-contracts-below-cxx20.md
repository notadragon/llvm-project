# CLANG-538: libc++ `<contracts>` is a hard error below C++20

**Kind:** defect (rejects-valid; extends the CLANG-419 cleanup)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-d-13)
**Affects:** libc++, `-std=c++17` or earlier, with or without `-fcontracts`;
any TU that includes `<contracts>`
**Workaround:** do not include `<contracts>` below C++20
**GCC:** correct -- libstdc++'s `<contracts>` is empty below C++20

## Symptom

[`libcxx_contracts_cxx17.cpp`](libcxx_contracts_cxx17.cpp),
`-std=c++17 -stdlib=libc++ -fcontracts -fsyntax-only`: 20 errors from the
header, starting

```
contracts:140:8: error: no type named 'source_location' in namespace 'std'
contracts:145:19: error: no member named 'source_location' in namespace 'std'
```

(and concepts after that).  Clang itself accepts `-fcontracts` in C++17 and
defines `__cpp_contracts`, so a contracts program cannot even include the
header.  GCC compiles the same TU.

## Cause

`libcxx/include/contracts` has no `_LIBCPP_STD_VER` guard around its body.
CLANG-419 records the missing guard as a style issue; this is its
behavioural consequence.  Fix: guard the body with `_LIBCPP_STD_VER >= 20`,
matching libstdc++'s `cxxmin = 20`.

## Watch test

`clang/test/Contracts/OpenBugs/libcxx-contracts-below-cxx20.cpp` (XFAIL),
mirrored in the GCC fork as an expected pass.
