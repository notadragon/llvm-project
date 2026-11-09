# CLANG-914: a proof shadow lets a speculative vtable change the real code

**Status:** open
**Kind:** defect
**Upstream:** `--` (proof shadows are ours)
**Measured:** 2026-11-09, this branch at `8e21e613c652` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/p4405-shadow-same-code-vtable.cpp`
**Found by:** PO7-Clang (D4405 follow-up program), probing what the shadows
leave in the debug information (the vtable's `__clang_vtable` variable)

## Symptom

```c++
struct V { virtual int f(int); virtual bool ok(int n) const { return n > 0; } };
bool use(int n) {
  V *v = new V;
  if (n > 1)
    contract_assert(v->V::ok(n));
  return v->ok(n);
}
```

`clang -cc1 -std=c++26 -fcontracts -fcontracts-p4405 -O2 -emit-llvm`,
`-fno-contracts-prove-assume -fcontract-evaluation-semantic=diagnose`
against `-fcontract-evaluation-semantic=ignore`: with the proof shadow,
`use` is `return n > 0;` (the `new` and the virtual call are gone); without
it, `use` allocates and calls through the vtable.  -O1 and -O3 likewise;
-O0 does not differ.

## Cause

`V`'s key function is defined elsewhere, so its vtable is external, and
an optimized module emits it speculatively (`available_externally`,
`EmitVTablesOpportunistically`) only if every inline virtual function of
`V` has been emitted.  The real code emits no `V::ok` (a virtual call does
not); `use`'s proof shadow does, for the predicate's qualified call.
`Release` ran `EmitVTablesOpportunistically` after
`emitContractProofShadows`, so it saw `V::ok` emitted, emitted the vtable,
and the real `v->ok(n)` was devirtualized through it and inlined.  The
shadows are meant to change nothing in the real code.

## Fix

`emitContractProofShadows` emits the speculative vtables the real code asks
for before the shadows, and drops those only the shadows ask for
afterwards (the proofs lose a devirtualization only a shadow-emitted inline
virtual function would allow).
