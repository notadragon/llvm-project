# CLANG-883: libc++ declares the P3400 labels without `-fcontracts-p3400`

**Status:** Open -- filed 2026-11-03
**Kind:** defect (a proposal's library surface is present when the proposal
is off)
**Upstream:** `--` (contracts are not upstream in Clang)
**Provenance:** ours: the P3400 library in libc++'s `<contracts>` and
`modules/std/contracts.inc`; stock libc++ has no labels
**Affects:** `libcxx/include/contracts` (`namespace labels`, declared
whenever the header is, C++20 and up) and `libcxx/modules/std/contracts.inc`
(exported unconditionally, "whether or not the compiler implements P3400
labels")
**Workaround:** none needed by a correct program; a program that names a
label without `-fcontracts-p3400` compiles when it should not
**Measured:** 2026-11-03, by reading the header at `ac3c2cda5a60`
**Watch test:**
[`OpenBugs/libcxx-labels-without-p3400.cpp`](../../clang/test/Contracts/OpenBugs/libcxx-labels-without-p3400.cpp)

## Reproducer

```c++
#include <contracts>
auto x = std::contracts::labels::empty_label;
```

`clang++ -std=c++26 -fcontracts -stdlib=libc++ -fsyntax-only` accepts it.
Only the `using contract_control namespace std::contracts::labels;`
directive is gated, on `__cpp_contracts_labels`.

## Why it is wrong

The labels namespace is P3400's library (D3400R5
[support.contract.labels]); without `-fcontracts-p3400` the proposal is
off and its library surface should be absent, as it is in libstdc++
(gated on `__cpp_lib_contracts_labels`).  It also makes the D4451
`-fcontracts-p4451` library decision impossible to follow: without P3400,
`std::contracts::labels` is to hold only `terminating`, of an internal
type, and with neither proposal there is to be no labels namespace (the
user, 2026-11-03: "the libc++ parts of p3400 should be gated on p3400
being enabled, that's a bug we need to fix").

## Fix

Gate the labels namespace in `<contracts>` and its exports in
`contracts.inc` on `__cpp_contracts_labels`, with the directive; under
`-fcontracts-p4451` without P3400 declare only `terminating`.
