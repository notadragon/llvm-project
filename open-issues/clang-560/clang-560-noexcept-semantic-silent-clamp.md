# CLANG-560: `noexcept_enforce` / `noexcept_observe` without `-fcontracts-p4298` are silently downgraded

**Kind:** defect (missing diagnostic; the requested semantic is not applied)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-d-16)
**Affects:** `-fcontract-evaluation-semantic=noexcept_enforce|noexcept_observe`
(and the same semantics in a configuration entry) without `-fcontracts-p4298`
**Workaround:** add `-fcontracts-p4298`
**GCC:** has the same defect (GCC-566 in that fork)

## Symptom

[`noexcept-semantic-silent-clamp.cpp`](noexcept-semantic-silent-clamp.cpp)
with `-fcontract-evaluation-semantic=noexcept_enforce` and no
`-fcontracts-p4298`: no diagnostic, and the contract is enforced as plain
`enforce`.  With `noexcept_observe`, a handler sees `semantic() == observe`
(2) rather than `noexcept_observe` (6).  A configuration entry
`{"output": {"semantic": "noexcept_observe"}}` behaves the same.
`-fcontracts-p4298` is documented as "Enable P4298 noexcept_enforce and
noexcept_observe evaluation semantics", so the silent downgrade is a surprise.

## Cause

The semantic is accepted when the options are parsed and later clamped by
`ContractOptions::clampToAllowed` (`clang/lib/Basic/ContractOptions.cpp`)
against an allowed mask that excludes the noexcept semantics without
`-fcontracts-p4298`.  Nothing checks at option time.

Fix direction: warn (or error) when an explicitly requested semantic needs a
flag that is off (driver, or `ParseLangArgs` in `CompilerInvocation.cpp`);
or document the downgrade.

## Watch test

`clang/test/Contracts/OpenBugs/noexcept-semantic-silent-clamp.cpp` (XFAIL;
accepts a warning or an error naming `-fcontracts-p4298`), mirrored in the
GCC fork by `g++.dg/contracts/cpp26/open-bug-noexcept-semantic-silent-clamp.C`,
which fails the same way (missing diagnostic, `xfail`).
