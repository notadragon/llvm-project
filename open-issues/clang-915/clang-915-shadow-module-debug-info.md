# CLANG-915: what a proof shadow's predicate names is described in -g output

**Status:** open
**Kind:** defect
**Upstream:** `--` (proof shadows are ours)
**Measured:** 2026-11-09, this branch at `8e21e613c652` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/p4405-shadow-debug-info-types.cpp`
**Found by:** PO7-Clang (D4405 follow-up program), mirroring gnu_gcc's
debug-info tests (X14-GCC) and checking GCC-998's shapes

## Symptom

```c++
struct T { int n; T(int n) : n(n) {} ~T(); bool ok() const { return n > 0; } };
int f10(int n) { contract_assert(T(n).ok()); return 10; }
int f11(int n) { contract_assert([&] { return n > 0; }()); return 11; }
```

`clang -cc1 -std=c++26 -fcontracts -fcontracts-p4405 -O1
-debug-info-kind=constructor -fno-contracts-prove-assume
-fcontract-evaluation-semantic=diagnose -emit-obj` against the same at
`-fcontracts-prove-optimize=0` (or `-fno-contracts-prove-shadow`): the
objects differ in `.debug_info`: `T` (with its constructor, destructor and
`ok`) is a retained type of the compile unit, and `f11`'s retained nodes
hold the lambda's closure type.  Likewise an explicit conversion's type
(`U(n)` with `U`'s constructor only declared, `W<int>(n)`), and the
`__clang_vtable` variable of an external vtable a shadow loads.  -Og, -O1,
-O2, -O3, -Os, -Oz; -O0 does not differ.  The code and the line table do
not differ.

## Cause

A shadow is emitted with its `CodeGenFunction`'s debug information
disabled, but the module's `CGDebugInfo` stays in place:
`EmitExplicitCastExprType` retains the conversion's type through
`getModuleDebugInfo()`, and the functions only a predicate uses (`T::T`,
the lambda's call operator), emitted by the shadow phase's `EmitDeferred`,
get their debug information -- `T::T`'s completes `T` (constructor
homing), the call operator's describes the closure type in `f11`'s scope.
The functions are deleted after the decision; their descriptions stay.  At
-O0 `emitContractProofShadows` already moved the `CGDebugInfo` away for the
shadow phase (for the `available_externally` bodies).

## Fix

`emitContractProofShadows` moves the module's `CGDebugInfo` away for the
whole shadow phase at every level, once a shadow is made.
