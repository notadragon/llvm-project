# CLANG-618: a label handler whose result is not violation_handled is taken as the facet and rejected

**Status:** Open.
**Kind:** defect.
**Affects:** measured 2026-09-30 at `e551cc96e842`.  GCC has the same defect
(GCC-622 in the gnu_gcc fork).
**Watch test:** `clang/test/Contracts/OpenBugs/label-handler-result.cpp`.

## Reproducer

    #include <contracts>
    struct lab_t {
      using assertion_control_object = lab_t;
      long handle_contract_violation(const std::contracts::contract_violation &) const
      { return 1; }
    };
    constexpr lab_t lab{};
    int f(int x) pre<lab>(x > 0) { return x; }

    $ clang++ -std=c++26 -fcontracts -fcontracts-p3400 -stdlib=libc++ -c t.cpp
    t.cpp:8:15: error: converting 'long' to incompatible type
      'std::contracts::violation_handled'

## Why it is wrong

D3400R5's `local_violation_label` concept requires the call's type to be
`void` or convertible to `violation_handled`, a scoped enumeration, so a
`long` or `int` result does not satisfy it: the label has no local violation
handler facet and the program is well formed (at most the near-miss warning
applies).  Facet detection (`SemaContract.cpp`) checks only that the call is
viable, then the trampoline's result conversion fails.

## Found

2026-09-30, on the GCC side while confirming GCC-163.
