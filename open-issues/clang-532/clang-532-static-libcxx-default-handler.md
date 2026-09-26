# CLANG-532: With libc++ linked statically, the default violation handler silently becomes libcontracts' fallback printer

**Kind:** defect (wrong behaviour, silent)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-d-6)
**Affects:** `-stdlib=libc++ -static-libstdc++` (or any static link of
libc++.a); every contract violation that reaches the default handler.  The
same exposure applies to the weak `__contract_dispatch_core_noexcept` when
sanitizer routing is the only contract source (the terminate-on-throw
barrier then disappears; not measured)
**Workaround:** link libc++ dynamically, or install a replacement handler
**GCC:** correct -- libstdc++exp is always static and prints the libstdc++
default

## Symptom

[`static_libcxx_default_handler.cpp`](static_libcxx_default_handler.cpp),
`-fcontracts -fcontract-evaluation-semantic=observe`:

```
dynamic libc++:      static_libcxx_default_handler.cpp:16: pre(x > 0) failed
-static-libstdc++:   contract violation in function int f(int) at ...:16: x > 0
```

The second line is libcontracts' minimal libc-only printer, not libc++'s
default handler.

## Cause

`libcontracts/dispatch.c` `__contract_dispatch_core` reaches the C++ default
through the weak reference `__contract_invoke_default_handler`, defined in
`libcxx/src/contracts.cpp`.  A weak undefined reference never extracts an
archive member, and nothing else in a plain contracts program references
`contracts.o`.  libstdc++exp's `contract26.cc` holds the default handler
alongside the compiler-called entry points, so it is always pulled in.  Fix:
define `__contract_invoke_default_handler` in the object that holds the
compiler-called entry points (`contracts_abi.cpp`), or give that object a
strong reference to it.

## Watch test

`clang/test/Contracts/OpenBugs/static-libcxx-default-handler.cpp` (XFAIL),
mirrored in the GCC fork as an expected pass.
