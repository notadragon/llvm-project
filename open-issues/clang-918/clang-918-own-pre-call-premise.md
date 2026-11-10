# CLANG-918: a function's own precondition that calls a function is no premise in its body

**Status:** open
**Kind:** defect
**Upstream:** `--` (the D4405 proofs are ours: `-fcontracts-p4405` exists
only on this branch)
**Measured:** 2026-11-09, this branch at `c7e0b969329e` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/p4405-shadow-own-pre-call-premise.cpp`
**Found by:** D4405 research (premises from predicates that call
accessors); gnu_gcc and EDG (through edg-gxx) behave the same way

## Symptom

```c++
#include <contracts>
using namespace std::contracts::labels;
struct C {
  int *p;
  int *get() const pre<always_prove>(p) { return p; }
  int *raw() const { return p; }
};
void use1(C &c) pre<always_prove>(c.get() != nullptr) { c.get(); } // cannot be proven
void use2(C &c) pre<always_prove>(c.raw() != nullptr) { c.get(); } // cannot be proven
void use3(C &c) pre<always_prove>(c.p != nullptr)     { c.get(); } // proven
```

`clang++ -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405
-stdlib=libc++ -O2 -S`: the body's call `c.get()` in `use1` and `use2` is
reported "contract assertion cannot be proven"; in `use3` it is proven.
Every -O level alike.  Measured further, with the own precondition's
semantic varied (`-fcontract-evaluation-semantic=` on a plain `pre`, or a
label):

* enforce and observe: the precondition `c.raw() != nullptr` is a premise
  (the call is proven);
* ignore, assume, prove and diagnose: it is not;
* `[[gnu::pure]] int *raw() const`: it is (measured under diagnose);
* an earlier `contract_assert(c.raw() != nullptr)` in the body analyzed
  with diagnose: it is (the obligation's own region is the premise).

## Expected

D4405R0, "Previous Assertions and Undefined Behavior": an earlier
assertion's predicate is assumed (an unguaranteed one -- ignore, an
unproven analysis evaluation -- making the proof conditional, which still
suppresses the diagnostic), and "a predicate that calls a function makes
the proof conditional unless the function is known to be free of side
effects and to return".  So the call in the predicate should at worst make
the proof conditional, and `raw`, an inline accessor, keeps it sound.  The
premise should be used: `use1` and `use2` proven.

## Cause

The premise is dropped entirely, before anything is emitted -- not an
`llvm.assume` emitted and then discarded.  A precondition's analysis
evaluation is made at each call (`DiagnoseCallerSideProvingContracts`);
in the function's own body only its runtime evaluation is emitted, and
under prove or diagnose that semantic is ignore
(`ContractStmt::ensureRuntimeSemantic`).  In a proof shadow,
`emitCheckForSemantic` hands it to `emitContractShadowAssumption`
(`clang/lib/CodeGen/ContractProveShadow.cpp`), which assumes an
evaluation that does not evaluate its predicate (ignore, assume) only if
`S.getCond()->HasSideEffects(getContext())` is false -- with possible
effects included, so any call of a function not marked `pure`/`const`
counts, and the function returns without emitting the predicate.  An
evaluated one (observe) has no such test, and enforce emits the check
itself, whose violation path does not return -- which is why enforce and
observe work -- and an attribute-pure accessor passes the test.  The real code emits
nothing for ignore or assume either, so there is no real-code assumption
to lose.

`noteContractPremiseCopy` (`ContractProvePremises.cpp`) applies the same
test to an ignore evaluation, so a callee's own precondition is lost the
same way to a caller that inlines the callee's premise copy.

## Fix scope

In `emitContractShadowAssumption` (and `noteContractPremiseCopy`), test
only side effects of the predicate's own
(`HasSideEffects(Ctx, /*IncludePossibleEffects=*/false)`, as
`placeShadowObligation` does for obligations), and emit the predicate with
a predicate tag so that `ContractShadowDecide.cpp` judges its calls as it
does an obligation's (`ShadowFacts::Callees`, `isSideEffectFree`): a call
not found side-effect free and returning makes the shadow's proofs
conditional.  Which tag (the shadow's facts are keyed on predicate tags
of obligations) and whether a dropped call's own preconditions must be
nested (E169) need checking; `ContractProveShadow.cpp`,
`ContractProvePremises.cpp`, and possibly `ContractShadowDecide.cpp`.
Small to moderate.
