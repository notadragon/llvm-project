# CLANG-964: P3595 configuration sources are ignored when a module file is compiled to code

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, `contracts-p3850-working` at `20f1b5e4f01a` (the
install, release build with assertions): the precondition calls
`__cxa_contract_violation_pre_enforce_pf`, not the observe entry point.
**Watch test:** `clang/test/Contracts/OpenBugs/module-pcm-codegen-config-file.cpp`
**Found by:** M2d-Clang (CLANG-948's fix), left as a gap
**Band:** `2400-p3595`

## Symptom

```
clang -cc1 -std=c++26 -fcontracts M.cppm -emit-module-interface -o M.pcm
clang -cc1 -std=c++26 -fcontracts -fcontract-configuration-file=observe.json \
  M.pcm -emit-llvm -o -
```

In the second phase of a two-phase named-module build, the command
compiling the module file to code takes its language options from the
file.  CLANG-948 made that command's `-fcontract-evaluation-semantic`
apply (the default semantic), but its P3595 configuration sources
(`-fcontract-configuration-file` and the other config options) are not
honoured: the module's functions use the default semantic instead of the
configured one.

## Expected

The configuration of the command that evaluates the assertions governs
them, as the default semantic does: with `observe.json` selecting
`observe`, `f`'s precondition calls the observe entry point.
