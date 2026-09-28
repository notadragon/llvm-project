# CLANG-546: The P3097 virtual-call wrapper drops the arguments of a C-variadic function

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-b-3; also c-a-4)
**Affects:** `-fcontracts-p3097`; a C-variadic virtual function with
contracts, called virtually
**Workaround:** avoid `...` on virtual functions with contracts
**GCC:** correct (its wrappers forward with `__builtin_va_arg_pack`)

## Symptom

- [`p3097-wrapper-variadic.cpp`](p3097-wrapper-variadic.cpp):
  `rb.sum (3, 10, 20, 30)` through a `Base&` prints `sum=<garbage>` (for
  example `-536059368`), expected `sum=60`.
- [`p3097-variadic.cpp`](p3097-variadic.cpp): the same through a `B&`
  parameter for a `B` and a `D` prints two garbage values, expected `6 106`.

## Cause

`EmitVirtualContractWrapperBody` (`clang/lib/CodeGen/CGContracts.cpp`)
forwards only `MD->parameters ()` through `EmitDelegateCallArg`; the
wrapper is an ordinary (non-musttail) function, so the `...` arguments never
reach the final overrider.  For a variadic method it should either be a
musttail forwarding thunk (as `CodeGenFunction::GenerateVarArgsThunk` /
CGVTables does for vararg thunks), or the interface contracts should be
checked at the call site instead of through the wrapper.

Decided (DECISIONS.md K12, a2): Clang checks such a call at the call site
instead of through the wrapper; GCC's wrapper forwards the variadic
arguments with `__builtin_va_arg_pack`, which Clang does not have.

## Watch test

`clang/test/Contracts/OpenBugs/p3097-variadic-wrapper.cpp` (XFAIL),
mirrored in the GCC fork.
