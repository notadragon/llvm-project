# CLANG-485: A throwing predicate escapes instead of becoming an evaluation_exception violation

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-2)
**Affects:** `-fcontracts` with exceptions on; a predicate that can throw only
through a constructor, `new`, a `dynamic_cast`/`typeid`, or a default argument
(or default member initializer) of an otherwise non-throwing call
**Workaround:** wrap the throwing part in a function call that is not
`noexcept`
**GCC:** correct (the violation is reported with
`detection_mode::evaluation_exception`)

## Symptom

[`predicate-throw-not-detected.cpp`](predicate-throw-not-detected.cpp), at
`-fcontract-evaluation-semantic=observe`, calls `f(-1)` inside
`try {} catch (...)` with one of four throwing predicates:

| CASE | predicate | Clang | GCC |
|---|---|---|---|
| 1 | `T(x).ok()` (throwing constructor) | `handler=0 escaped=1` | `handler=1 escaped=0` |
| 2 | `&dynamic_cast<const D &>(gb) != nullptr` (`bad_cast`) | `handler=0 escaped=1` | `handler=1 escaped=0` |
| 3 | `check(x)`, `noexcept` callee with a throwing default argument | `handler=0 escaped=1` | `handler=1 escaped=0` |
| 4 | `new int[x] != nullptr` (`bad_array_new_length`) | `handler=0 escaped=1` | `handler=1 escaped=0` |

The predicate is emitted with no EH region, so the exception leaves `f`
instead of reaching the violation handler.

## Cause

`CodeGenFunction::emitCheckForSemantic` (`clang/lib/CodeGen/CGContracts.cpp`)
wraps the predicate in the evaluation-exception try/catch only when the
file-local `StmtCanThrow` says it can throw.  `StmtCanThrow` (a copy of the one
in `CGCoroutine.cpp`) recognises only `CallExpr`, `CXXThrowExpr` and
`CXXBindTemporaryExpr`.  It misses `CXXConstructExpr`, `CXXNewExpr` and
throwing `dynamic_cast`/`typeid`, and it cannot see into `CXXDefaultArgExpr` or
`CXXDefaultInitExpr`, whose `children()` are empty.  The comment in
`EmitPostconditionCaptureInit` already admits the constructor gap.

Fix direction: use Sema's `canThrow` (compute it in Sema and keep a bit on the
`ContractStmt`) rather than a partial copy in CodeGen.

## Watch test

`clang/test/Contracts/OpenBugs/predicate-throw-constructor.cpp`,
`predicate-throw-dynamic-cast.cpp`, `predicate-throw-default-arg.cpp` and
`predicate-throw-new-array.cpp` (each XFAIL), mirrored in the GCC fork by the
expected pass `g++.dg/contracts/cpp26/open-bug-predicate-throw-not-detected.C`.
