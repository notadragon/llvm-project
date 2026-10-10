# CLANG-673: a weak default selector returns assume, which no selector may return

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-10-10 by GCC's M24 (GCC-690 in gnu_gcc's
`open-issues/`); the fix direction is notadragon_wg21 DECISIONS.md E66, so
it is not fixed until that is answered
**Affects:** C and C++, `-fcontracts-allow-assume` with a P3595
configuration entry whose output has both `"semantic": "assume"` and a
`"dynamic"` selector with `"provideweak": true`; measured with the local
install (`adf703fe951e`) 2026-10-10
**Workaround:** name `ignore` as the default semantic instead
**GCC:** the same (GCC-690)

## Symptom

[`OpenBugs/dynamic-weak-default-assume.cpp`](../../clang/test/Contracts/OpenBugs/dynamic-weak-default-assume.cpp)
with its configuration

    {"output": {"semantic": "assume",
                "dynamic": {"linkage": "C", "name": "sel", "provideweak": true}}}

and no user-supplied `sel`: the check calls the violation handler with
semantic `enforce` and the program terminates (exit 134).  The C form,
[`OpenBugs/c-dynamic-weak-default-assume.c`](../../clang/test/Contracts/OpenBugs/c-dynamic-weak-default-assume.c),
does the same.  With `ignore` as the default it runs clean, and so it does
with `assume` when `-fcontracts-allow-assume` is absent (the semantic is
then not admitted and resolves to ignore before the weak default is
written).

## Cause

`getOrCreateDynamicSelector` in `clang/lib/CodeGen/CGContracts.cpp` gives
the weak fallback the contract's compile-time semantic as its return value
(`static_cast<int>(DefaultSem)`), here `assume`.  The dispatch that
follows maps only a selector's legal results (ignore, observe, enforce,
quick_enforce, plus the noexcept semantics under `-fcontracts-p4298`) to an
effective semantic; any other value is the invalid selection, which is
reported as an enforced violation.  The configuration is accepted without a
diagnostic, so nothing tells the user.

## Fix

Pending DECISIONS.md E66: the weak default returns `ignore` for an
`assume` default (recommended; one line here), the configuration is
rejected, a selector may return `assume` (treated as `ignore`), or the
behaviour stays.  The same answer applies to GCC-690.

## Watch tests

`clang/test/Contracts/OpenBugs/dynamic-weak-default-assume.cpp` and
`OpenBugs/c-dynamic-weak-default-assume.c` (`XFAIL: *`); GCC's are
`g++.dg/contracts/cpp26/open-bug-dynamic-weak-default-assume.C` and
`gcc.dg/contracts/open-bug-c-dynamic-weak-default-assume.c`.
