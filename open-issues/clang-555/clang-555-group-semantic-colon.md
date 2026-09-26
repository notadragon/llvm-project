# CLANG-555: `-fcontract-group-evaluation-semantic=` cannot name a P3100 group

**Kind:** defect (rejects valid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-d-1)
**Affects:** `-fcontract-group-evaluation-semantic=<group>:<semantic>` where
the group name contains `:`, which is every P3100 group (`ub:...`)
**Workaround:** use a configuration entry,
`-fcontract-configuration='[{"match":{"kind":"implicit","group":"ub:expr.mul.div.by.zero"},"output":{"semantic":"observe"}}]'`
**GCC:** has the same defect (GCC-554 in that fork)

## Symptom

[`group-semantic-colon.cpp`](group-semantic-colon.cpp) with
`-fcontracts-p3100 -fcontract-group-evaluation-semantic=ub:expr.mul.div.by.zero:observe`:

```
error: contract group name "expr.mul.div.by.zero:observe" is an invalid value
```

The same group in a JSON entry (the workaround above) works: the division by
zero is reported and the program continues and exits 0.

## Cause

`ContractOptions::addUnparsedContractGroup` and `ContractOptions::initConfig`
(`clang/lib/Basic/ContractOptions.cpp`) split the argument with
`split(':')`, so the group is `ub` and the rest is taken as the semantic.
Splitting at the last `:` is not enough on its own:
`ContractOptions::validateContractGroup` also rejects `:` in a group name.

Fix direction: `rsplit(':')`, and let `validateContractGroup` accept `:`
(at least for the `ub:` prefix) on this path.

## Watch test

`clang/test/Contracts/OpenBugs/group-semantic-colon.cpp` (XFAIL; a run test
that checks the group is routed to observe), mirrored in the GCC fork by
`g++.dg/contracts/cpp26/open-bug-group-semantic-colon.C` (`dg-do compile`,
`dg-xfail-if`).
