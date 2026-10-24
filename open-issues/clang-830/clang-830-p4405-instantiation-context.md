# CLANG-830: a P4405 diagnostic in a template instantiation names no instantiation

**Status:** Open -- filed 2026-10-23 by M6-Clang (refinable-body program,
the check owed from B1-GCC)
**Kind:** defect (diagnostic quality)
**Upstream:** `--` (contracts are not upstream in Clang)
**Mirror of:** gnu_gcc B1-GCC (`1ff5a935dcf`, the instantiation backtrace on
deferred diagnostics; its tests are "Mirror: none")
**Measured:** 2026-10-23, the installed release build of `72f53a83a873`
**Watch test:** `clang/test/Contracts/OpenBugs/p4405-template-instantiation-context.cpp`

## Symptom

```c++
template <int N> int f (int x) { contract_assert (x > N); return sink (x); }
template <int N> int g (int x) { return f<N> (x); }
int h (int x) { return g<6> (x); }
```

with `-fcontracts-p4405 -fcontract-evaluation-semantic=diagnose` prints

```
t.cpp:1:34: warning: contract assertion cannot be proven [-Wcontract-unproven]
```

and nothing else, at `-O0` (the evaluation decided at once), at `-O2` (decided
after the proof module) and at `-O2 -fno-contracts-prove-shadow` alike; the
"always false" folding diagnostic of `contract_assert (N < 0)` is the same.
A Sema diagnostic in `f<6>` would be followed by "in instantiation of
function template specialization 'f<6>' requested here" (at the call in
`g`) and the same for `g<6>` (at the call in `h`).  The reader cannot tell
which instantiation a warning is about.  gnu_gcc prints the full backtrace
on both of its paths since B1-GCC.

## Cause

Every P4405 diagnostic -- the immediate ones (`diagnoseUnprovenContract`,
`reportContractProofsNow`) and the deferred ones (`decideContractProofs`) --
is issued by code generation, after Sema has finished and its
instantiation stack (`CodeSynthesisContexts`) is gone.  So the deferred path
is no worse than the immediate one: neither has the context.  The deferred
records keep only source locations (`ObligationRecord`).

## Fix direction

Not small, so not made in M6-Clang: a note chain needs, per evaluation, the
instantiation path that led to its function -- available directly only one
level deep (`FunctionDecl::getPointOfInstantiation()`, whose enclosing
function code generation cannot map back to a declaration) -- so Sema would
have to record the path when it instantiates a function holding a P4405
evaluation (or when it makes the evaluation's obligation), and code
generation pass it with each obligation, as gnu_gcc's handles do
(`c_contract_diagnostic_context`).  Respect `-ftemplate-backtrace-limit`.
