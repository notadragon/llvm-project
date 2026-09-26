# CLANG-556: A configuration entry with an unsupported key applies to every contract

**Kind:** defect (wrong code: the wrong semantic is applied)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-d-2)
**Affects:** P3595 configuration entries whose `match` uses a criterion Clang
does not implement (`module`, `function`), or whose `output` has an unknown key
**Workaround:** none short of removing the entry
**GCC:** has the same defect (GCC-555 in that fork)

## Symptom

[`unsupported-criterion.cpp`](unsupported-criterion.cpp) with
[`unsupported-criterion.json`](unsupported-criterion.json)
(`{"match": {"module": "other"}, "output": {"semantic": "ignore"}}`):

```
warning: unknown key 'module' in 'match' object in contract configuration from unsupported-criterion.json [-Wcontract-configuration]
```

and then `f(-1)` is not checked and the program exits 0; it should be
enforced.  The entry was meant for another module, but with the key dropped
it has no criteria left and matches every contract.  The same holds for
`"function"`, and for `{"match": {"kind": "pre"}, "output": {"semantic":
"ignore", "bogus": 1}}`.  P3595, "File Format": "Any entry that specifies an
input or output type that is not supported should be skipped".

## Cause

`ContractOptions::parseConfigJSON` (`clang/lib/Basic/ContractOptions.cpp`):
`warnUnknownKeys` only warns, and the entry is kept regardless.

Fix direction: when `warnUnknownKeys` finds an unknown `match` or `output`
key, warn and skip the entry.  (Implementing the `function` / `module`
criteria is CLANG-86; this defect is about what happens until then.)

## Watch test

`clang/test/Contracts/OpenBugs/unsupported-criterion.cpp` (XFAIL, with its
`.json`), mirrored in the GCC fork by
`g++.dg/contracts/cpp26/open-bug-unsupported-criterion.C`, which fails the
same way (`dg-do run`, `dg-xfail-run-if`).
