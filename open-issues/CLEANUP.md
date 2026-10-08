# Cleanup Owed on This Branch

Code that works but should be tidied: style, comments, naming, dead code,
duplication, organization.  Nothing here changes behaviour.  Once an item
turns out to be wrong behaviour it stops being a cleanup: record it as a
defect in [`README.md`](README.md) (with a writeup and a watch test) and
delete it here.

IDs come from the same sequence as `README.md` and `../bug-reports/`, and are
never reused.  A row is deleted when the cleanup lands; git history is the
record.  **Where** gives the file and, where one was recorded, a line number
as of the `360ffd98d8e0` head -- lines drift, so search by content.  Rows marked
"(unverified)" were recorded by a review that could not confirm the
observation still holds; check before acting.

| ID | Cleanup | Where |
|----|---------|-------|
| CLANG-176 | Config errors abort before the main file is lexed, so config-error tests cannot use `-verify` (possible follow-up) | `clang/test/Contracts/p3595-config-errors.cpp:1-6`, `clang/lib/Frontend/CompilerInvocation.cpp:4874-4879` |
| CLANG-178 | The combined-label method facets are still inline constrained methods on `__combined_label` rather than decomposed deducing-this bases; revisit once the explicit-object/inherited `compute_semantic` defects are fixed | -- |
| CLANG-186 | Misalignment predicate (`EmitImplicitMisalignedGuard`) restates the sanitizer's bit-test (also recorded as CLANG-458); reviewer "acceptable", no user disposition | `CGContracts.cpp:1136-1140`, `CGExpr.cpp:923-927` |
| CLANG-189 | `ContractQuery` hand-assembled at 4 Sema sites (+4 StmtCXX, +2 CGContracts), group-attr fallback and Ignore-bit rule duplicated; want one query builder | `SemaContract.cpp:844,859`, `StmtCXX.cpp:448,472` |
| CLANG-190 | `ContractFacetProbeArgs`/`facetCallViable` used only by near-miss warning; detection path re-rolls probe/lookup preamble 4-6 times | `SemaContract.cpp:268,308` |
| CLANG-201 | Facet names as 16+ bare string literals; near-miss list and `ContractFacetProbeArgs::build` dispatch hand-kept in sync; Step 6 re-scans methods by name | `SemaContract.cpp:1106-1108` |
| CLANG-208 | P4283 requires-clause substituted twice on the instantiation path (atom by atom for satisfaction, then whole for storage) (the duplicated non-template predicate in SemaContract is done) | `TreeTransform.h` (`TransformContractStmt`) |
| CLANG-241 | `.patched` violation globals rebuilt on every call, never cached (duplicate identical globals per dynamic-dispatch arm) | `CGContracts.cpp:778-781` |
| CLANG-372 | `isReferenceToNonConstCapture` decides `NCCK_Contract` from two oracles, `getContractConstification` and its own scope walk (`PassedThroughContract`); the `DeclRefExpr` bits are gone since M9 | `SemaExpr.cpp` (`isReferenceToNonConstCapture`) |
| CLANG-419 | `<contracts>` declares a bare `namespace std::contracts`, outside libc++'s versioning namespace; moving it changes the exported symbols' mangling (notadragon_wg21 `DECISIONS.md` E39).  The rest of the header is in libc++ style since M9 | `libcxx/include/contracts` |
| CLANG-421 | The P3290 data block and descriptor are built twice, by libcontracts' `c_fill_block` and by `libcxx/src/contracts.cpp` (each comment names the other since M9); sharing one needs a new libcontracts symbol (notadragon_wg21 `DECISIONS.md` E40) | `libcxx/src/contracts.cpp`, `libcontracts/c_api.c` |
| CLANG-472 | Replace `EvaluateContracts` parameter threaded through `EvalInfo` with a Sema RAII override (later, per the user 2026-09-25) | `include/clang/AST/Expr.h:758`, `lib/AST/ExprConstant.cpp:5974,22402` |
| CLANG-587 | StmtCanThrow is a partial copy of Sema::canThrow | -- |
| CLANG-588 | facet calls are hand-built in IR, and facet lookup is re-done in CodeGen | -- |
| CLANG-589 | RethrowAnalysis is a permissive allow-list interpreter | -- |
| CLANG-595 | The implicit-capture-used-only-in-a-contract diagnostic words one shape oddly (see fan-out c-b-5) | `clang/lib/Sema/SemaContract.cpp` (`LambdaCaptureChecker`) |
| CLANG-597 | For a generic lambda, the contract implicit-capture error uses the generic "reference to local variable declared in enclosing function" wording instead of the contract-capture wording (noted in the GCC fork's GCC-503) | `clang/lib/Sema/SemaExpr.cpp` |
| CLANG-598 | After a lambda implicit-member-access error in a constructor precondition, Clang adds a follow-on "void not contextually convertible to bool" error | `clang/lib/Sema/SemaContract.cpp` |
| CLANG-601 | A parameter named from a local class inside a free function's contract is reported as "declared in enclosing context", not "enclosing function 'f'": the parameter has no function DeclContext yet when the declarator's contract is parsed | `clang/lib/Sema/SemaExpr.cpp` (`diagnoseUncapturableValueReferenceOrBinding`) |
