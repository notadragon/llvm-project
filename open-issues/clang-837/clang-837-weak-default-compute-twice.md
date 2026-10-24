# CLANG-837: a dynamic selector's weak default applies compute_semantic twice

**Status:** Open -- filed 2026-10-24 by gnu_gcc's W1-GCC (found by R2-Clang);
fix owed by W2-Clang
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang)
**Mirror:** gnu_gcc GCC-906, fixed there
**Affects:** `getOrCreateDynamicSelector` (`clang/lib/CodeGen/CGContracts.cpp`)
and its two callers, which pass the contract's eagerly-resolved runtime
semantic as the weak default's return value; the C path likewise
**Workaround:** define the selector, or use a `compute_semantic` that is
idempotent on its own results
**Measured:** 2026-10-24, this branch's install of `6cdd5bbeef1d`, by hand
(no lit run)
**Watch test:**
[`OpenBugs/p3595-dynamic-weak-default-compute.cpp`](../../clang/test/Contracts/OpenBugs/p3595-dynamic-weak-default-compute.cpp)

## Symptom

The watch test: the configuration selects enforce through a selector the
program does not define; the label's `compute_semantic` maps enforce to
observe and observe to ignore.  With the same configuration but no
`dynamic`, the contract is evaluated with observe (the handler is called
once).  With the weak default the handler is never called (the test
aborts).

R2-Clang's probe (`p4405-clang-implementation.md`, R2-Clang): allowed
{noexcept_observe, noexcept_enforce, quick_enforce}, compute maps
noexcept_enforce to quick_enforce and quick_enforce to observe, configured
noexcept_enforce, `-fcontracts-p4298`: statically the program traps; with
the weak default it reports a noexcept_enforce violation.

## Cause

D3595R1 (the `dynamic` output): the weak version "returns the `semantic`
specified for the output", and the returned semantic is then adjusted to
the allowed set and passed through `compute_semantic`.  Clang's weak
default returns the runtime semantic, to which both were already applied,
and the dispatch table (`precomputeDynamicTable`) applies them again.  The
weak definition is also one per symbol and the label per contract, so
every contract sharing the selector gets the first one's post-label
semantic.

## Fix (gnu_gcc's, `GCC-906`)

The weak default returns the matched configuration entry's own semantic,
before the allowed set and the label are applied -- also not adjusted to
the flags (a configured noexcept_observe without `-fcontracts-p4298` is
returned as noexcept_observe and evaluated as observe), so every
translation unit, C or C++, emits the same definition.  gnu_gcc's tests:
`p3595-dynamic-weak-default-{compute,shared-label,configured}.C`,
`p3098-dynamic-capture-weak-compute.C`,
`gcc.dg/contracts/c-dynamic-weak-default-configured.c` (and the GCC-only
caller-side `p3595-caller-dyn-weak-compute.C`).
