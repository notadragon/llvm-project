# CLANG-619: the ASan stock-callback guardrail ignores routed pointer-compare/subtract

**Status:** Open.
**Kind:** defect.
**Affects:** measured 2026-09-30 at `e551cc96e842`.  GCC's libsanitizer copy
has the same defect (GCC-623).
**Watch test:** `clang/test/Contracts/OpenBugs/asan-guardrail-pointer-compare.cpp`.

## Reproducer

    extern "C" void __asan_set_error_report_callback(void (*)(const char *));
    static void cb(const char *) {}
    int main() { __asan_set_error_report_callback(cb); }

    $ clang++ -std=c++26 -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
        -fcontracts-allow-assume -fsanitize=address,pointer-compare \
        -fsanitize-semantic=address:assume,pointer-compare:noexcept_observe \
        -stdlib=libc++ t.cpp
    $ ./a.out        # exits 0: the callback is registered

With `address:noexcept_observe` as well, the call is refused.

## Why it is wrong

`__asan_set_error_report_callback` (`compiler-rt/lib/asan/asan_report.cpp`)
reads `AsanContractSemantic()` with its default argument, the address check.
`address:assume` emits no address descriptor while
`__asan_contract_semantic_pointer_compare` is routed, so pointer-compare
reports go to the contract-violation handler and the stock callback is
accepted anyway.  Fix direction: refuse when any of the three descriptors is
routed.

## Found

2026-09-30, while confirming CLANG-141 (whose dedup half is refuted: the
pointer-pair report path is not deduplicated at all, as in stock).
