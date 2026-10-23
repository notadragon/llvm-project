# CLANG-827: `evaluation_semantic_set` has `remove`, not `erase`

**Status:** Open -- filed 2026-10-23; not fixed (recorded by instruction)
**Kind:** defect (a member the wording names is missing)
**Upstream:** `--` (contracts are not upstream in Clang)
**Mirror:** gnu_gcc's libstdc++ `<contracts>` also provides only
`remove`; no GCC row or mirror test yet
**Affects:** `std::contracts::evaluation_semantic_set` in
`libcxx/include/contracts`
**Workaround:** call `remove(s)`
**Measured:** 2026-10-23, this branch's install of `a16e84eff550`, by hand
(no lit run)
**Watch test:**
[`OpenBugs/evaluation-semantic-set-erase.cpp`](../../clang/test/Contracts/OpenBugs/evaluation-semantic-set-erase.cpp)

## Symptom

```
evaluation-semantic-set-erase.cpp:19:5: error: no member named 'erase' in 'std::contracts::evaluation_semantic_set'
```

## Cause

D3400R5 [support.contract.control.semset.mod] renamed the modifier that
takes a semantic out of the set to `constexpr void
erase(evaluation_semantic s);` (*Ensures:* `contains(s)` is `false`).
libc++ still declares it under the earlier name, `remove`.

## Fix

Rename `remove` to `erase` and update its callers and tests
(`libcxx/test/std/contracts/evaluation_semantic_set.compile.pass.cpp` calls
`remove`); whether to keep `remove` as a deprecated spelling is the user's
call.  Mirror in libstdc++.
