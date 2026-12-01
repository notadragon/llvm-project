# CLANG-925: a destructor's postcondition runs before the virtual bases are destroyed

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/dtor-post-after-virtual-base.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-5; the case comes from #229978's design document and EricWF's efcs `contracts-review-20261009` branch (`contracts-structor-variants.cpp`, `contracts-destructor-vbases.cpp`)
**Stack PR:** S6 (S5 for quick_enforce) (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
bool vbase_gone = false;
struct V { ~V() { vbase_gone = true; } };
struct S : virtual V { ~S() post(vbase_gone) {} };
int main() { S s; }
```

The complete-object destructor (D1) runs members, bases, then the postcondition, then the virtual base: the postcondition sees the virtual base alive.  Every semantic, -O0 and -O2.

## Expected

The postconditions of a destructor are evaluated on normal exit, after all subobjects, virtual bases included, are destroyed ([expr.call]).  Our GCC is right.
