# CLANG-934: a coroutine with a throwing precondition crashes unwinding a promise-constructor exception under observe

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/coroutine-observe-pre-exn-slot.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-14; the case comes from EricWF's efcs `contracts-review-20261009` branch (`Runnable/coroutine-contracts.cpp`, `test_ramp_exceptions`)
**Stack PR:** S6 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
bool check();                     // may throw
struct Task { struct promise_type { promise_type() { throw 42; } /* ... */
  /* initial_suspend's awaiter: await_resume() may throw */ }; };
Task lazy(Param p) pre(check()) { co_await std::suspend_always{}; }
// -fcontract-evaluation-semantic=observe -O0; call lazy() in a try block
```

Segfault in `_Unwind_Resume`.  The precondition's landing pad (observe catches an exception from the predicate) uses the function's `exn.slot` before `llvm.coro.begin`, and the initial `await_resume` handler uses it after, so CoroSplit spills the slot into the frame, copying it at `coro.begin`.  The promise constructor's landing pad stores into the frame's copy, but `eh.resume` reloads the ramp's own, stale slot.  enforce, quick_enforce, ignore and -O1 do not crash; reduced from M1's unreduced case.

## Expected

The exception reaches the caller's handler.  EricWF's branch marks `exn.slot`/`ehselector.slot` `!coro.outside.frame` (his `coro.cpp` CHECKs it).
