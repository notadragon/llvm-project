# CLANG-885: the contracts options do not follow the option rule

**Status:** Open -- filed 2026-11-04
**Kind:** defect (options combine "last wins" or are silently dropped where
the settled rule makes them additive, errors or warnings)
**Upstream:** `--` (contracts are not upstream in Clang)
**Provenance:** ours: the contracts option handling in
`clang/lib/Driver/ToolChains/Clang.cpp`, `CommonArgs.cpp`
(`wantsCxxContracts`, `needsContractsRuntime`) and
`clang/lib/Frontend/CompilerInvocation.cpp`
**Affects:** every contracts option combination listed below
**Workaround:** do not pass contradictory contracts options
**Measured:** 2026-11-04, with the local install (`80107d9af177`)
**Watch test:**
[`OpenBugs/contract-options-p3850-no-p3400.cpp`](../../clang/test/Contracts/OpenBugs/contract-options-p3850-no-p3400.cpp)

## The rule

notadragon_wg21 DECISIONS.md E175-E178 (the "option rule" in
`p4451-milestones.md`): every per-paper option given positively turns
`-fcontracts` on and is an error when contracts end up off, which only a
final explicit `-fno-contracts` does; negative per-paper options are always
allowed; options are additive.  In C, `-fcontracts-p3100`,
`-fcontracts-p4298` and `-fcontracts-p4405` relate to `-fcontracts-p4299` in
the same way.  P4451 is on when `-fcontracts-p4451`, P3400 or P3850 is on
after all options; `-fno-contracts-p4451` is an error whenever P3400 ends
up on.  The contracts options that mean nothing with contracts off, and the
P4405 sub-options given positively without P4405, warn that they have no
effect; negative forms never warn; `-fcontract-violation-information=`
never warns; `-fsanitize-noncontract-callbacks` warns without
`-fcontracts-p3100`.

## What Clang does instead

* `-fno-contracts-p3400 -fcontracts-p3850`: P4451 is off
  (`__clang_contracts_p4451` undefined, `__cpp_contracts` 202502): cc1
  derives P4451 from P3400's final value only.
* `-fcontracts-p3400 -fno-contracts-p4451`: accepted, P4451 off.
* `-fno-contracts -fcontracts-p3400` (either order): accepted with
  "argument unused during compilation: '-fcontracts-p3400'".
* In C, `-fcontracts-p3100`, `-fcontracts-p4298` and `-fcontracts-p4405`
  leave `-fcontracts-p4299` off (`_Pre` is not recognized), and
  `-fno-contracts-p4299` with them is no error.
* `-fcontract-evaluation-semantic=observe` (and the other contracts
  options) with contracts off: only "argument unused during compilation";
  `-fno-contracts-allow-assume` with contracts off draws the same warning
  although a negative form asks for nothing.
* `-fcontracts -fcontracts-prove-fold` without P4405: no warning.
* `-fsanitize=null -fsanitize-noncontract-callbacks` without
  `-fcontracts-p3100`: no warning.

## Reproducer

```c++
#ifndef __clang_contracts_p4451
#error "P4451 is on"
#endif
```

`clang++ -std=c++23 -fno-contracts-p3400 -fcontracts-p3850 -fsyntax-only`
hits the `#error`.

## Fix

Decide the rule in the driver from the final option values (errors and
warnings there, where the options are still visible), forward the result to
cc1, and have cc1 derive P4451 from P3400 or P3850.
