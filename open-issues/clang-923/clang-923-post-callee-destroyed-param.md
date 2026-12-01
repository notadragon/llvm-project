# CLANG-923: a postcondition reads a callee-destroyed parameter after its destruction

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/post-callee-destroyed-param.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-3; the case comes from Chuanqi Xu's `contracts_take2` branch (`cxx26-contracts-parameter-cleanup.cpp`) and EricWF's efcs `contracts-review-20261009` branch (`contracts-postcondition-callee-destroyed-params.cpp`, `coro-contracts.cpp`, `Runnable/function-contract-order.cpp`)
**Stack PR:** S5/S6 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
struct [[clang::trivial_abi]] P { int v = 1; P() {} P(const P &o) : v(o.v) {} ~P() { v = -1; } };
bool alive(const P &p) { return p.v == 1; }
void f(const P p) post(alive(p)) {}
int main() { f(P()); }
```

The callee destroys `p` before evaluating the postcondition, which reads the destroyed object and fails (enforce: abort).  The same for a coroutine's original parameter (the ramp's postcondition), and for every class-type parameter under the Microsoft ABI, where the callee always destroys parameters.

## Expected

Postconditions are evaluated before the parameters are destroyed ([expr.call]).
