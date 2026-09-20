# CLANG-20: The contracts feature-test macros are absent below C++26, though the feature works there

**Kind:** defect
**Status:** Open
**Affects:** `-fcontracts` and the per-paper flags at C++20 and C++23 with
libc++; all seven `__cpp_lib_*` contracts macros
**Workaround:** test the language macros -- `__cpp_contracts`,
`__cpp_contracts_message`, `__clang_contracts_p3290` and the rest are all
defined at those dialects -- or require C++26.

## Symptom

`-fcontracts` enables contract assertions below C++26, and below C++26 the
library facility works: `<contracts>` declares its types and a replacement
violation handler can be declared and called.  The feature-test macros that
are supposed to announce that do not follow.  Measured 2026-09-20 with
`-stdlib=libc++ -fcontracts-p3850`:

| dialect | language macros defined | `__cpp_lib_*` contracts macros defined |
|---|---|---|
| c++20 | 9 | **0** |
| c++23 | 9 | **0** |
| c++26 | 9 | 7 |

```cpp
// clang++ -stdlib=libc++ -std=c++23 -fcontracts-p3850 -fsyntax-only t.cpp
#include <contracts>

#ifdef __cpp_contracts          // defined: 202606L
# ifndef __cpp_lib_contracts    // NOT defined -- this fires
#  error "the language says yes and the library says no"
# endif
#endif
```

So a translation unit can use the facility and cannot detect it, which is the
one thing a feature-test macro exists to prevent.

## Cause

`libcxx/include/version` gates each contracts entry correctly, on the language
macro the corresponding flag predefines:

```c
# ifdef __cpp_contracts
#   define __cpp_lib_contracts                           202502L
# endif
...
# ifdef __clang_contracts_p3290
#   define __cpp_lib_contracts_api                       202606L
# endif
```

but the whole run of them, lines 667 to 687, sits inside the
`#if _LIBCPP_STD_VER >= 26` block that opens at line 574 and closes at 688.
The dialect test therefore overrides every one of the flag tests, and the
flag tests cannot decide anything below C++26.

## What is NOT broken, which bounds this row

libc++'s `<contracts>` does not wrap its body in `#ifdef __cpp_lib_contracts`.
It gates individual sections on `__cpp_lib_contracts_api`,
`__cpp_contracts_postcondition_captures` and so on, or on
`_LIBCPP_BUILDING_LIBRARY`, and `std::contracts::contract_violation` itself is
declared unconditionally.  So at `-std=c++23 -fcontracts` the reproducer above
compiles, a handler taking that type can be declared, and the facility
behaves.  This row is about the macros only.

Our GCC branch had the same structural mistake in `version.def` -- a dialect
floor ANDed onto entries that already gated on the language macro -- and there
it also emptied the header, because libstdc++'s `<contracts>` does wrap its
whole body.  That half was fixed on the GCC side on 2026-09-20; this half was
found while measuring whether the two libraries agreed.

## Why it went unnoticed

Every feature-test-macro test on this branch compiles at C++26 and only at
C++26.  All twenty `RUN:` lines across `clang/test/Contracts/*-ftm*.cpp` and
their `*-undefined` counterparts pass `-std=c++26`, which is exactly the
dialect where the enclosing block is satisfied and the entries are reached.
Nothing in the suite asks what happens one dialect down.

## Coverage owed with the fix

A dialect-pinned sibling for the existing FTM tests -- the same macro checks
at `-std=c++23`, and at `-std=c++20` if that is kept as the floor.  Pinning
matters: a test that leaves the dialect to the harness will be run at the
dialect that already passes.
