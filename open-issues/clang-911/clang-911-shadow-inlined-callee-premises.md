# CLANG-911: a shadow takes no non-guaranteed premise from the callees it inlines

**Kind:** defect
**Status:** Open -- recorded 2026-11-06 (D4405 follow-up program, X2-Clang;
notadragon_wg21 DECISIONS.md E196 item 2: Section 4.5 stands, the
prototypes are to change; E199 (the options, gnu_gcc's GCC-993) is
unanswered, so not fixed)
**Upstream:** `--` (fork-only: P4405)
**Affects:** the P4405 proof shadow (`clang/lib/CodeGen/ContractProveShadow.cpp`,
`CodeGenFunction::emitContractShadowAssumption`, `emitContractProofShadow`;
`ContractShadowDecide.cpp`, which moves the shadows and the real functions
they call into the proof module)
**Watch test:** `clang/test/Contracts/OpenBugs/p4405-shadow-inlined-premise.cpp`

## Symptom

Reduced from D4405R0's `D4405R0-implexample-bindels-expected` example:

```c++
int idx(int x) post(r : r == 0) { return x; }
void h1(int x) { int i = idx(x); contract_assert<prove>(i == 0); }
inline int idx2(int x) { contract_assert(x == 0); return x; }
void h3(int x) { int i = idx2(x); contract_assert<prove>(i == 0); }
void h2(int x) { contract_assert(x == 0); contract_assert<prove>(x == 0); }
```

At `-O2` with `-fcontract-evaluation-semantic=observe` or `=ignore`
(installed clang, 2026-11-06), `h1` and `h3` are "contract assertion
cannot be proven"; `h2` is proven, conditionally (`-Rcontract-proof`:
"proof shadow: proven, conditional").  With `enforce` or `quick_enforce`
all three are proven.  D4405R0 Section 4.5 says an `observe` or `ignore`
premise makes a proof conditional, and a conditional proof is not
diagnosed; so `h1` and `h3` should be proven conditionally, as `h2` is.
In the bindels example the call of `value()` in the `else` branch relies
on `index()`'s postcondition, and is diagnosed under `observe` and
`ignore` for this reason.

## Cause

A shadow takes an `observe`, `noexcept_observe` or `ignore` evaluation as a
premise only where it emits that evaluation itself:
`emitContractShadowAssumption` places `if (!pred) unreachable` after the
evaluation, and marks the shadow conditional, only while a proof shadow is
being emitted (`ContractShadow->InShadow`); in a real function it only
lists the function for the premise bookkeeping.  A shadow is a copy of one
function; the functions it calls are the real ones, moved with it into the
proof module and inlined there.  The real code of an `observe` evaluation
is a check whose violation path continues, and that of an `ignore`
evaluation is nothing, so once `idx` (its postcondition, emitted in its
own body) or `idx2` (its `contract_assert`) is inlined into `h1`'s or
`h3`'s shadow, nothing says `r == 0` after the call.  A terminating check
is real code and survives inlining; an `assume` evaluation is an
`llvm.assume` in the real code too; only the non-guaranteed premises are
lost.  Unlike gnu_gcc (GCC-993), nothing is folded away too early: the
regions were never in the real code to begin with, and both semantics
fail for the same reason (gnu_gcc's `ignore` postcondition half is
GCC-885).

## Fix direction

Give the shadows the callees' non-guaranteed premises without changing the
real code (the proofs gained are only ever conditional, so nothing new is
assumed under `-fcontracts-prove-assume`).  E199's options as they map
here: (a) does not apply (there are no regions to keep unfolded); (b) a
"premise clone" -- emit a second copy of each function whose code holds an
observe or ignore evaluation (a list like the refinable one
`noteContractRefinableBody` keeps), with `emitContractShadowAssumption` active and no obligations,
and point the shadows' calls at it in the proof module; any shadow that
calls one is conditional (or conditional only if it inlines one); fits
Clang's design, which already emits shadows as second `GenerateCode`
copies; (c) a caller-side premise after each call in a shadow for the
callee's postconditions (the result bound to the result name, as
`CallerSideBinding` binds a precondition's parameters): covers the bindels
example, not a callee's `contract_assert` (`h3`).
