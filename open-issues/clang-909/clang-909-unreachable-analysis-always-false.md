# CLANG-909: an analysis evaluation that is never reached is "always false"

**Kind:** defect
**Status:** Open -- recorded 2026-11-06 (D4405 follow-up program, X2-Clang;
notadragon_wg21 DECISIONS.md E195)
**Upstream:** `--` (fork-only: P4405)
**Affects:** the P4405 proving strategies (`clang/lib/CodeGen/ContractProve.cpp`,
`proveContract`; `CodeGenModule::diagnoseUnprovenContract`)
**Watch test:** `clang/test/Contracts/OpenBugs/p4405-unreachable-always-false.cpp`

## Symptom

```c++
void g(int x) pre<always_prove>(x != 0);
void f2(int *p) {
  if (!p) return;
  if (p != nullptr) g(1);
  else g(0);                             // error: always false
}
void f4(int x) {
  if (x > 5) return;
  if (x > 10) contract_assert<always_prove>(false);  // error: always false
}
```

Measured with the installed clang (`d4b5615c59ca`) at `-O0`, `-O1` and
`-O2`: both marked lines are "contract predicate is always false", though
neither evaluation is ever reached.  The same for an assertion in a loop
that never runs (`for (int i = 0; i < 0; ++i)`) and a call behind a
condition the optimizers fold (`y > 0 && y < 0 ? g(0) : y`).  What a
constant condition rules out (`if (0) {...}`, after `if (i >= 6) return;`
with `const unsigned i = 9`, after `return;`) is never emitted, so it is
never analyzed: Clang accepts the R1 reproducers `red_dead.cpp` f1 and
`red_dead2.cpp`, P4021's `main6_b` and `main26 -DARRAY -DFIXED`; and a label
inside such code makes code generation emit it (`ContainsLabel`), so a
`goto` or a `switch` into it is still analyzed (no gnu_gcc GCC-992
counterpart).

## Cause

The folding strategy answers "always false" at once, and `proveContract`
returns that answer before the proof shadow is asked, so a shadow that
would find the evaluation unreachable never sees it.

## Fix direction (E195's answer)

An evaluation proven unreachable is proven, not "always false" or
unproven.  When a shadow can decide the evaluation, defer a folded "always
false" to it, keeping "always false" if the shadow finds it reached.  -O0
need not catch it.
