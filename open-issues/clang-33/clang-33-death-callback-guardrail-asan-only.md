# CLANG-33: The death-callback guardrail reads only the ASan routing state

**Kind:** defect
**Status:** Open -- found 2026-09-25 (review round #12, gcc-review-10f F-9 / CD-3)
**Affects:** `-fcontracts-p3100` with UBSan, TSan or MSan checks routed to the
contract-violation handler, in a program that calls
`__sanitizer_set_death_callback`
**Workaround:** none; do not install a death callback in a routed program
**GCC:** has the same defect (same runtime code)

## Symptom

Under ASan routing, `__sanitizer_set_death_callback` refuses with a fatal
"stock death callbacks are disabled under contract routing" error.  Under
UBSan, TSan or MSan routing (each with `:noexcept_enforce`) it installs the
callback silently.
[`death-callback-guardrail-asan-only.cpp`](death-callback-guardrail-asan-only.cpp)
with `-fsanitize=undefined -fsanitize-semantic=undefined:noexcept_enforce`:

```
callback installed
... runtime error: signed integer overflow ...
...:21: implicit(signed-integer-overflow) failed
death callback ran
```

A TSan-routed data race likewise ends `implicit(data-race) failed` followed by
`death callback ran`.

## Cause

`compiler-rt/lib/sanitizer_common/sanitizer_termination.cpp`,
`__sanitizer_set_death_callback`: the guard reads only the weak
`__asan_contract_semantic`; its comment still says routing is ASan-specific.
The UBSan (`__ubsan_contract_semantic[]`, `ubsan_diag.cpp`), TSan
(`__tsan_contract_semantic`, `tsan_rtl_report.cpp`) and MSan descriptors are
not consulted.  The guard should refuse when any routed descriptor is active,
with a message that does not name AddressSanitizer.

## Watch test

`clang/test/Contracts/OpenBugs/death-callback-guardrail-ubsan.cpp` and
`death-callback-guardrail-tsan.cpp` (XFAIL), mirrored in the GCC fork.  MSan
has no GCC counterpart and no separate watch test; the fix is one guard.
