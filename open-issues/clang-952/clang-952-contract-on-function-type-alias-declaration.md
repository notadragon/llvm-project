# CLANG-952: a function declared through a function type alias cannot carry contracts

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/contract-on-function-type-alias-declaration.cpp`
**Found by:** owed by notadragon_wg21 DECISIONS.md E228.1 (yronglin r4012493993 on #221139; Chuanqi's `cxx26-contracts-declarators.cpp`)
**Stack PR:** S1 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
using ft = int(int);
ft f post(r: r != 0);
```

"'post' can only appear on a function declaration" (also for a typedef and for a member).

## Expected

Accepted: the declarator declares a function ([dcl.decl.general], [class.mem.general]); P2900R14's "Function Type Aliases" subsection says so.  Only the alias itself cannot carry contracts (`contract-on-function-typedef.cpp`).  `contract-declarator-positions.cpp` pins the rejection and must flip with the fix (its header also still points at an `OpenBugs/contract-on-function-typedef.cpp` that is no longer there).
