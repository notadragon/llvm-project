# CLANG-912: a proof shadow under -fmerge-functions crashes the compiler

**Status:** open
**Kind:** defect
**Upstream:** `--` (proof shadows are ours)
**Measured:** 2026-11-07, this branch's install of `6375b12cf3bd`
(assertions enabled)
**Watch test:** `clang/test/Contracts/OpenBugs/p4405-shadow-merge-functions.cpp`
(control without `-fmerge-functions`: `p4405-shadow-same-code-icf.cpp`)
**Found by:** X12-Clang (D4405 follow-up program), mirroring gnu_gcc's
`p4405-shadow-same-code-icf.C` (GCC-907)

## Symptom

```c++
extern int sink(int);
__attribute__((noinline)) static int check(int x) { return sink(x) + sink(x * 2); }
__attribute__((noinline)) int r(int x) { return sink(x) + sink(x * 2); }
int f(int n) {
  contract_assert(check(n) > 0);
  return r(n);
}
```

```
clang -cc1 -std=c++26 -fcontracts -fcontracts-p4405 \
  -triple x86_64-unknown-linux-gnu -O2 -fmerge-functions \
  -fcontract-evaluation-semantic=diagnose -Wno-contract-unproven \
  -emit-llvm -o t.ll t.cpp
```

aborts with

```
llvm/lib/IR/Globals.cpp:418: bool llvm::GlobalValue::isDeclaration() const:
Assertion `isa<GlobalAlias>(this) || isa<GlobalIFunc>(this)' failed.
...
#13 decideShadows(...) ContractShadowDecide.cpp
#14 clang::CodeGen::decideContractProofs(...)
```

with or without `-fcontracts-prove-assume`, for `-emit-llvm`, `-emit-obj`
and `-S` alike.  `check` is called only by the predicate of `f`'s
assertion, so only by `f`'s proof shadow, and has `r`'s body.  With
`-fno-contracts-prove-shadow`, with `ignore` or `enforce` (no obligation,
so no shadow), or without `-fmerge-functions`, it compiles, and the real
code is the same in each (`p4405-shadow-same-code-icf.cpp`).  Two
identical functions that the real code calls (`a` and `b` both called from
`f`) do not crash.

`-fmerge-functions` is a `-cc1` option (`-Xclang -fmerge-functions`), not a
driver one, so the reach is limited; `-mllvm -enable-merge-functions` is the
other way in and is untested.

## Cause (not yet diagnosed)

The assertion fires on a `GlobalValue` whose kind is none of the four, which
is what a use of a deleted value looks like.  The likely story: in the proof
module MergeFunctions merges `check` into `r` (or the reverse) and erases
one of them, and `decideShadows` still holds a `Function *` for it (the
shadow-to-real map, the set of functions a shadow uses, or the premise-copy
map) and queries it after the pipeline.  The fix is to drop or refresh such
pointers across the proof pipeline (a `WeakVH`/`ValueMap`, or re-looking up
by name), or to leave MergeFunctions out of the proof module's pipeline.

## Provenance

Ours: stock Clang has no proof shadows, and the same command without them
compiles.
