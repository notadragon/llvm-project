# CLANG-781: which leaf a virtual call through a null pointer is

**Status:** Open here (branch-only: the checks are a P3850 extension); the
expected behaviour is DECISIONS.md E102 (a)
**Kind:** defect
**Upstream:** `--` (the checks are ours)
**Measured:** this branch's install of 2026-10-15 (`4d44363fadf3`) and
gnu_gcc's install of `b8315f1159b`, at -O0 and -O2
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-null-virtual-call.cpp`

## Symptom

With `struct V { virtual void h(); }` and `vp` null, a virtual call
`vp->h()` (`(*vp).h()`, `vp[0].h()`, and since CLANG-777's fix
`vp[1].h()`) reads the vtable pointer through `vp`.  Clang reports it
under `ub:expr.unary.dereference.nullptr.indirection`, as every member
function call; gnu_gcc reports it under `.access` (its ubsan pass checks
the vtable-pointer load).  A `dynamic_cast` to a reference of `*vp` reads
the vtable pointer too; both compilers report it under `.indirection`
(Clang since CLANG-780's fix).

## Expected

DECISIONS.md E102.  Clang's `p3100-null-constant-subscript.cpp` and
`p3100-null-pointer-arith-constant.cpp` pin `vcall` under `.indirection`;
gnu_gcc's `p3100-null-constant-subscript*.C` pins it under `.access`.
