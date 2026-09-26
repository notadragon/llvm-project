# CLANG-527: libc++ nothrow enforced manual violation returns from a `[[noreturn]]` function under P4298

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-d-1)
**Affects:** libc++ with `-fcontracts-p3290 -fcontracts-p4298`;
`std::contracts::handle_enforced_contract_violation(std::nothrow, ...)` whose
violation handler returns normally
**Workaround:** compile without `-fcontracts-p4298` (the call then reports
`enforce` and aborts), or have the handler not return
**GCC:** correct -- libstdc++ aborts after the handler returns, with and
without `-fcontracts-p4298`

## Symptom

[`p4298_nothrow_enforce_returns.cpp`](p4298_nothrow_enforce_returns.cpp),
`-fcontracts -fcontracts-p3290 -fcontracts-p4298`:

```
-O0:  handler: semantic=7 / Segmentation fault                      (rc 139)
-O2:  handler: semantic=7 / libc++abi: terminating due to uncaught foreign exception (rc 134)
no -fcontracts-p4298:  handler: semantic=3 / Aborted                (rc 134)
```

The handler sees `noexcept_enforce` (7), returns, and control falls off the
end of the `[[noreturn]]` function into whatever follows it.

## Cause

`libcxx/src/contracts.cpp` `__run_violation_handler` aborts after the handler
only for `evaluation_semantic::enforce`, not for `noexcept_enforce`.  The
`nothrow_t` overload of `handle_enforced_contract_violation` in
`libcxx/include/contracts` then runs `__libcpp_unreachable()` after the call,
so the return is undefined behaviour.  The manual path re-implements
libcontracts' dispatch instead of going through `__cxa_contract_violation`
(as libstdc++ does), whose core aborts for both enforce semantics.  Fix:
abort for `noexcept_enforce` too (or dispatch through the ABI entry), and put
`std::abort()`, not `__libcpp_unreachable()`, after the call in the header.

## Watch test

`clang/test/Contracts/OpenBugs/p4298-nothrow-enforce-returns.cpp` (XFAIL),
mirrored in the GCC fork as an expected pass.
