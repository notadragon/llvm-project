# CLANG-498: A P3595 selector name with a leading `::` mangles to a nonexistent symbol

**Kind:** defect (rejects valid: link failure)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-16)
**Affects:** P3595 dynamic selection with a `"C++"`-linkage selector whose
`"name"` starts with `::`
**Workaround:** drop the leading `::` (`"name": "my_sel"`)
**GCC:** has the same defect (GCC-501 in that fork)

## Symptom

[`dyn-selector-leading-scope.cpp`](dyn-selector-leading-scope.cpp) with
[`dyn-selector-leading-scope.json`](dyn-selector-leading-scope.json)
(`"dynamic": {"linkage": "C++", "name": "::my_sel"}`) defines
`std::contracts::evaluation_semantic my_sel()` at namespace scope.  Both
compilers emit a reference to `_ZN06my_selEv` while the definition is
`_Z6my_selv`, so the link fails (`undefined reference to 'my_sel()'`).  With
`"name": "my_sel"` both link and run (`handled`, `continued`).

Same family, not covered by the watch test: a selector in an inline namespace
(`namespace lib { inline namespace v1 { ... my_sel(); } }`, `"name":
"lib::my_sel"`) is referenced as `_ZN3lib6my_selEv` while the definition is
`_ZN3lib2v16my_selEv`, on both compilers: the name is turned into a symbol
without name lookup.

## Cause

`MangleDynamicSelectorName` (`clang/lib/CodeGen/CGContracts.cpp`) hand-mangles
the name by splitting it on `::` and emitting every component, including the
empty one before a leading `::`, as a `<source-name>`: `_ZN06my_selEv`.  The
configuration-file parser accepts the empty component.  The same hand-rolled
mangler also cannot produce `_ZSt` for `std::`, or abi tags.

Fix direction: strip a leading `::` and diagnose other empty components when
the configuration is parsed; better, declare the selector as a `FunctionDecl`
and mangle it through the `MangleContext`.

## Watch test

`clang/test/Contracts/OpenBugs/dyn-selector-leading-scope.cpp` (XFAIL, with
its `.json`), mirrored in the GCC fork by
`g++.dg/contracts/cpp26/open-bug-dyn-selector-leading-scope.C`, which fails
the same way (`dg-do link`, `dg-xfail-if`).
