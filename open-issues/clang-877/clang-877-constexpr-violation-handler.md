# CLANG-877: a `constexpr` or `consteval` `::handle_contract_violation` is accepted

**Status:** Open -- filed 2026-10-29
**Kind:** defect (an ill-formed replacement handler is accepted)
**Upstream:** `--` (contracts are not upstream in Clang)
**Mirror:** gnu_gcc `g++.dg/contracts/cpp26/pr128202.C` and
`violation-handler-constexpr.C`
**Affects:** `Sema::CheckContractViolationHandler` in
`clang/lib/Sema/SemaContract.cpp`
**Workaround:** none needed; do not declare the handler `constexpr` or
`consteval`
**Measured:** 2026-10-29, this branch's install of `a8acc96cd5cd`, by hand
**Watch test:**
[`OpenBugs/violation-handler-constexpr.cpp`](../../clang/test/Contracts/OpenBugs/violation-handler-constexpr.cpp)

## What the wording requires

[dcl.constexpr]/1: a function declared with the `constexpr` or `consteval`
specifier is implicitly an inline function.  [dcl.fct.def.replace]/2: a
replacement function shall not be declared `inline`.  So either specifier
on `::handle_contract_violation` makes the program ill-formed, exactly as
`inline` does.

## Reproducer

```c++
#include <contracts>

consteval void handle_contract_violation(
    const std::contracts::contract_violation &) {}

int main() { contract_assert(false); }
```

```
clang++ -std=c++26 -fcontracts -stdlib=libc++ \
    -fcontract-evaluation-semantic=observe -c t.cpp
```

Accepted silently (exit 0), and likewise with `constexpr`.  The explicit
`inline` spelling is rejected with "'::handle_contract_violation' must not
be declared 'inline'".

## Cause

`CheckContractViolationHandler` diagnoses `FD->isInlineSpecified()` only,
which is the `inline` keyword; the implicit inline of `constexpr` and
`consteval` is not seen.
