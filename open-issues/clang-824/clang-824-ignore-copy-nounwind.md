# CLANG-824: an inline function whose contract assertion this TU ignores is marked nounwind, though another TU's copy may throw

**Status:** Open -- filed 2026-10-21 by M1-GCC (refinable-body program);
fix owed to M6-Clang
**Kind:** defect (wrong code across translation units)
**Upstream:** `--` (contracts are not upstream in Clang)
**Mirror of:** gnu_gcc GCC-896 (direction B of the refinable-body design,
`notadragon_wg21: src/pubs/impl/p3850impl/docs/superpowers/specs/2026-10-21-refinable-body-design.md`)
**Measured:** 2026-10-21, this branch's install of `4994cb6e1059`, -O2
**Watch test:** owed to M6-Clang -- mirrors of gnu_gcc's seven
`g++.dg/contracts/cpp26/open-bug-ignore-ipa-replaceable-*.C` (filed from
a GCC-only milestone, which runs no Clang suite)

## Symptom

TU I defines `[[gnu::noinline]] inline int f (int x) { contract_assert
(x > 0); return x; }` with the assertion ignored and calls it from
`int use_catch (int y) { try { return f (y); } catch (...) { return -1; } }`
and from `int use_dtor (int y) { D d; return f (y); }`; TU E defines the
same `f` with the assertion observed (or enforced), a violation handler
that throws, and E's copy is the one the linker keeps.  Then:

| Form | Expected | Clang |
|---|---|---|
| `use_catch (-5)` | `-1` | `std::terminate` |
| `use_dtor (-5)` caught in `main` | `d` destroyed | destructor skipped |
| the same, `f` a function template | `-1` | `std::terminate` |
| C99 inline `f` in C, `-fexceptions`, C++ handler, `-O2 -fno-inline` | cleanup runs | cleanup skipped |
| `f` calls an inline `h` defined after it | `-1` | `-1` (correct) |
| handler writes a global the caller reloads after the call | reload sees it | correct |

The semantic of a contract assertion may differ between the copies of an
inline function ([basic.contract.eval]; P2900 section 3.5.11), so no
choice of semantic allows the handler to run and the caller's handler or
cleanup to be skipped.

## Cause

`TryMarkNoThrow` (`clang/lib/CodeGen/CodeGenFunction.cpp:1594`) marks a
function `nounwind` when no instruction in this TU's body may throw, and
skips only `isInterposable()` definitions; `linkonce_odr` is not
interposable, and the ignored assertion leaves no call.  Callers in the
TU then use `call` instead of `invoke`.  LLVM's own attribute inference
requires an exact definition, which is why the memory form and the
"defined later" form are correct.  The C99 inline form appears at -O2
only; its cause (an `available_externally` body) is not yet established.

## Fix direction

M6-Clang: skip `TryMarkNoThrow` for a function holding a contract
evaluation whose semantic is not settled when its definition may be
replaced (`mayBeDerefined()`); find what marks the C99 inline caller's
call `nounwind`; mirror the GCC watch tests (Runnable split-file tests),
plus FileCheck tests that the `linkonce_odr` function lacks `nounwind`
while static and strong external controls keep it.
