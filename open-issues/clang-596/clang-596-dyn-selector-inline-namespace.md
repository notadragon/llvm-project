# CLANG-596: A P3595 selector in an inline namespace mangles to a nonexistent symbol

**Kind:** defect (rejects valid: link failure; wrong code with `provideweak`)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, late-1,
while writing CLANG-498)
**Affects:** P3595 dynamic selection with a `"C++"`-linkage selector whose
`"name"` reaches the function through an inline namespace, or whose
declaration carries an `abi_tag`
**Workaround:** spell the inline namespace in the configuration
(`"name": "lib::v1::my_sel"`); drop the `abi_tag`
**GCC:** has the same defect (GCC-605 in that fork)

## Symptom

[`dyn-selector-inline-namespace.cpp`](dyn-selector-inline-namespace.cpp) with
[`dyn-selector-inline-namespace.json`](dyn-selector-inline-namespace.json)
(`"dynamic": {"linkage": "C++", "name": "lib::my_sel", "provideweak": false}`)
defines the selector in `namespace lib { inline namespace v1 { ... } }`.
`lib::my_sel` names it by ordinary qualified lookup, but:

```
nm: T _ZN3lib2v16my_selEv      (the definition)
    U _ZN3lib6my_selEv         (the reference from the check)
ld: undefined reference to `lib::my_sel()'
clang++: error: linker command failed with exit code 1
```

GCC emits the same pair.  With `"name": "lib::v1::my_sel"` both link and
print `handled`, `continued`.  With `"provideweak": true` both link, the
synthesized weak `_ZN3lib6my_selEv` is called instead of the user's selector,
and the program aborts under the default `enforce`: the selector is silently
bypassed.

The same happens for `namespace lib { [[gnu::abi_tag("x")]] ... my_sel(); }`:
definition `_ZN3lib6my_selB1xEv`, reference `_ZN3lib6my_selEv`, on both
compilers.

## Cause

`MangleDynamicSelectorName` (`clang/lib/CodeGen/CGContracts.cpp`), called
from `getOrCreateDynamicSelector`, hand-mangles the configured string
component by component.  No name lookup is done, so a declaration reached
through an inline namespace (or carrying an `abi_tag`, or in `std`, which
needs `St`) is never found and the symbol is built as if the function were a
direct member of each spelled namespace.

Fix direction: look the name up in Sema (qualified lookup follows inline
namespaces) and mangle the found `FunctionDecl` through the `MangleContext`;
synthesize a declaration only when nothing is declared.  Sibling of CLANG-498
(leading `::`).

## Watch test

`clang/test/Contracts/OpenBugs/dyn-selector-inline-namespace.cpp` (XFAIL,
with its `.json`), mirrored in the GCC fork by
`g++.dg/contracts/cpp26/open-bug-dyn-selector-inline-namespace.C`, which fails
the same way (`dg-do link`, `dg-xfail-if`).  The `abi_tag` shape is not
covered.
