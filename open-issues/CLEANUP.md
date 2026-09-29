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
| CLANG-174 | Constexpr vbase-lifetime check reuses the `dynamic_cast of ...` note for an implicit base conversion; add a note variant (was "sole blocker to upstreaming") | `clang/lib/AST/ExprConstant.cpp:3249`, `clang/test/SemaCXX/constexpr-vbase-lifetime.cpp:18,32` |
| CLANG-175 | `-Wno-gcc-install-dir-libstdcxx` workaround also in the Contracts lit config; remove with its cause | `clang/test/Contracts/lit.local.c` |
| CLANG-176 | Config errors abort before the main file is lexed, so config-error tests cannot use `-verify` (possible follow-up) | `clang/test/Contracts/p3595-config-errors.cpp:1-6`, `clang/lib/Frontend/CompilerInvocation.cpp:4874-4879` |
| CLANG-177 | Consolidate Clang `p3100-p3850-implies.cpp` into `p3850-implies.cpp`, as GCC did | `p3850-implies.cpp`, `p3100-clang-implementation.md:175` |
| CLANG-178 | The combined-label method facets are still inline constrained methods on `__combined_label` rather than decomposed deducing-this bases; revisit once the explicit-object/inherited `compute_semantic` defects are fixed | -- |
| CLANG-179 | Decide "C++26 or later" from the standard's value, not a hardcoded list of `-std` spellings (third instance of the bug) | `g++spec.cc:180-211`, `CommonArgs.cpp:1025-1029` |
| CLANG-180 | `Runnable/p4283-constraint-forms.cpp:11-16` still claims "KNOWN DIVERGENCE: Clang requires an extra pair of parentheses", and the body uses `((...))`. That was fixed by llvm `b93b086df262` | `rq.cpp`, `Runnable/p4283-constraint-forms.cpp:11-16` |
| CLANG-181 | Before upstreaming the CLANG-1 fix, give the implicit derived-to-virtual-base conversion its own note: it currently says "dynamic_cast of ..." | `clang/test/SemaCXX/constexpr-vbase-lifetime.cpp:18,32` |
| CLANG-182 | "This is a terrible hack" comment in libc++ `source_location`, flagged as a code-quality item before upstreaming | -- |
| CLANG-183 | `OpenBugs/postcondition-undeduced-result.cpp` narrates history ("That fork has now FIXED it"), shouts in caps, cites the other fork's GCC-49, and sits in `OpenBugs/` while pinning no Clang bug | `clang/test/Contracts/OpenBugs/postcondition-undeduced-result.cpp:3-23`, `OpenBugs/postcondition-undeduced-result.cpp` |
| CLANG-184 | Clang tests cite CLANG-21 (no dir) and cross-fork GCC-3/GCC-45 | `Contracts/p3098-capture-destructible.cpp:8`, `Contracts/contract-constexpr-repeat-call-shapes.cpp:9` |
| CLANG-185 | P3100 paper-number/milestone tags in `CGContracts.cpp` comments ("byte-identical to no P3100"); deferred by reviewer as systemic, not by user | `CGContracts.cpp:796,824`, `CGContracts.cpp` |
| CLANG-186 | Misalignment predicate restates the sanitizer's bit-test; reviewer "acceptable", no user disposition | `CGContracts.cpp:1136-1140`, `CGExpr.cpp:923-927` |
| CLANG-188 | Clang commit messages on the working branch still cite gnu_gcc hashes that are not on the current GCC branch, so a public commit message points at dead history | -- |
| CLANG-189 | `ContractQuery` hand-assembled at 4 Sema sites (+4 StmtCXX, +2 CGContracts), group-attr fallback and Ignore-bit rule duplicated; want one query builder | `SemaContract.cpp:844,859`, `StmtCXX.cpp:448,472` |
| CLANG-190 | `FacetProbeArgs`/`facetCallViable` used only by near-miss warning; detection path re-rolls probe/lookup preamble 4-6 times | `SemaContract.cpp:268,308` |
| CLANG-191 | Evaluation-semantic range `1..7` and dynamic-table `4` open-coded; no named First/Last constants | `SemaContract.cpp:611,944`, `StmtCXX.h:1466` |
| CLANG-192 | Two comments say `1..7` ends at NoexceptObserve (=6); 7 is NoexceptEnforce | `SemaContract.cpp:606` |
| CLANG-193 | `RebuildAutoResultName` (TreeTransform subclass, ~31 lines, copied FIXME) is dead | `SemaContract.cpp:117-153`, `SemaTemplateDeduction.cpp:5282` |
| CLANG-194 | Six helpers at global scope with external linkage and generic names (`ScopeEntry`, `getScopeEntries`, `FacetProbeArgs`...) | `SemaContract.cpp:268` |
| CLANG-195 | `ScopeEntry` has 2 dead methods (`capturesVariable`, `getCaptureIfCaptured`) and 2 write-only fields; `ScopeWalker::Scopes` write-only | `SemaContract.cpp:1653-1677` |
| CLANG-196 | `OldVD` used only in an assert (unused-variable under NDEBUG); redundant `CSI &&` after early continue | `SemaContract.cpp:1767` |
| CLANG-197 | ~15 unused includes copied from SemaStmt.cpp (ObjC, OpenMP, CUDA, CharUnits, TypeOrdering, StructuralEquivalence, TargetInfo, SmallString, SmallPtrSet, ScopeExit, StringExtras, STLForwardCompat, CXXInheritance...) | `SemaContract.cpp:13-56`, `SemaStmt.cpp` |
| CLANG-198 | 16 of 18 asserts in 1st half lack messages; commented-out assert beside weaker live one; dead `CSR &&`; `std::any_of` by-value lambda | `SemaContract.cpp:1573` |
| CLANG-199 | Change-log comments and internal plan labels (T4, T6) remain; partly reworded since | `SemaContract.cpp:878` |
| CLANG-200 | Three different tests for "has compute_semantic" (lookup w/o accessibility filter, range, -1 sentinel) | `SemaContract.cpp:930-939` |
| CLANG-201 | Facet names as 16+ bare string literals; near-miss list and `FacetProbeArgs::build` dispatch hand-kept in sync; Step 6 re-scans methods by name | `SemaContract.cpp:1106-1108` |
| CLANG-202 | `///` vs `//` doc style split; `applyLabelFacets` undocumented; `populateContractSemanticState` doc duplicated on decl and def | `SemaContract.cpp:977`, `Sema.h:3280-3282` |
| CLANG-203 | `resolveContractConfig` takes `SmallVector<std::string> &` in-out; sibling takes `ArrayRef` | `SemaContract.cpp:835-837` |
| CLANG-204 | Seven dead `Sema` contract-scope entry points (incl. stub `getInterveningFunctionScopesForContracts` returning `{}`) + `getDeclContextForFunctionScopeIndex` | `SemaContract.cpp:3397`, `Sema.h:3374-3376` |
| CLANG-205 | Three write-only `ContractScopeRecord` fields (`StartFunctionIndex`, `HadNoFunctionScope`, `FunctionScopeStartAtPush`; two store same value) | `SemaContract.cpp:3449`, `Sema.h:7159` |
| CLANG-206 | `-Wunused-variable` on `TestDC` under NDEBUG (goes away if CB-2 deletes the function) | `SemaContract.cpp:3305-3306` |
| CLANG-207 | Contract-transform loop + all-discarded epilogue + BuildContractSpecifierDecl/setContracts written three times with three comments | `SemaContract.cpp` |
| CLANG-208 | P4283 requires-clause satisfaction test duplicated in SemaContract and TreeTransform; clause substituted/evaluated twice on instantiation path; ordering comment unexplained | `SemaContract.cpp:2494-2506`, `TreeTransform.h:9407-9412` |
| CLANG-209 | "odr-use of FD's own non-reference parameter" test written three times (one as an IIFE) | `SemaContract.cpp:2159` |
| CLANG-210 | `ParamReferenceChecker` doc comment is upstream's ARC-checker comment pasted whole | `SemaContract.cpp:2040-2041` |
| CLANG-211 | Comment says "remove const" over code that adds const when not const-qualified; also `not` spelling | `SemaContract.cpp:3474-3475` |
| CLANG-212 | Narrative "the latter is a static_cast, so this test never actually filtered anything" remains at the first site (other two sites reworded) | `SemaContract.cpp:2517-2520` |
| CLANG-213 | `// There's got to be a better way to do this.` | `SemaContract.cpp:2660` |
| CLANG-214 | `// This is probably BAD BAD NOT GOOD. / But it works nicely.` | `SemaContract.cpp:2855-2856` |
| CLANG-215 | Changelog-style "P2900's pre-R9 rule ... in its second hiding place" paragraph survives a partial rewrite | `SemaContract.cpp:2907-2911` |
| CLANG-216 | Bug-tracker number `PR126897` in a source comment | `SemaContract.cpp:2071` |
| CLANG-217 | Truncated TODO ("too invasive to do dur") is the only doc on LambdaCaptureChecker | `SemaContract.cpp:3120-3122` |
| CLANG-218 | Open design TODO "Revisit whether the contract specifier needs rebuilding" in shipping code | `SemaContract.cpp:2610-2611` |
| CLANG-219 | Three commented-out statements (`// WalkUpContractScopesTest();`, two disabled copies of one assert, one with bogus `S.`) | `SemaContract.cpp:2950` |
| CLANG-220 | Scope-walker block (ContractScopeRecord alias, ScopeEntry, ScopeWalker, getScopeEntries, getInterveningScopeEntries, getInterveningContractEntry) at external linkage, no anon namespace | `SemaContract.cpp:1648-1808` |
| CLANG-221 | Idioms spelled 2-3 ways: base alias (`inherited`/`super`/`Inherited`, two unused), `dyn_cast_or_null`/`cast_or_null` vs `dyn_cast_if_present`, `*this`/`SemaRef`/`auto &S = *this`, `-1`/`unsigned(-1)` sentinel, `not` | `SemaContract.cpp:123` |
| CLANG-222 | Asserts without messages (66 of 70 from line 1648 on); dead assert restating the array early-return | `SemaContract.cpp` |
| CLANG-223 | Literal select index `/*must be const*/ 2` beside `DiagSelector::DS_NotConst` | `SemaContract.cpp:2343` |
| CLANG-224 | `getAllContractScopes` is a forwarder alias of `getContractScopes`; adjacent getLast*ContractScopeForContext loops written two ways | `SemaContract.cpp:3336-3341`, `Sema.h:7199` |
| CLANG-225 | Redundant `setOwningFunction` before `setContracts` (which already does it) at two sites | `SemaContract.cpp:2621-2622`, `Decl.cpp:3824-3828` |
| CLANG-226 | PostconditionCaptureDecl cloning hand-rolled at five sites with differing setter subsets; wants a CreateClone helper | `SemaContract.cpp:1274`, `TreeTransform.h:9333` |
| CLANG-227 | `Sema::BuildContractSpecifierDecl` is a two-line forwarder to `ContractSpecifierDecl::Create` | `SemaContract.cpp:2551-2557` |
| CLANG-228 | Not clang-format clean -- now 5 hunks (was 2), two lines over 80 cols | `SemaContract.cpp:2272-2274` |
| CLANG-229 | Typos: `ThisxScope`, "It's primary", "it's previous"/"it's a specialiazation", "interviening", "to do dur" (non-contrac fixed) | `SemaContract.cpp:2484` |
| CLANG-230 | RebuildContractSpecifierForDecl clone of a capture does not copy access (sites 1274/1322 set AS_public) | `SemaContract.cpp:2712` |
| CLANG-231 | `ContractAssertionKind` enum unused and lacks PostCapture=6/Implicit=7; `assertionKindValue` open-codes literals under a false "cannot drift" comment | `ContractOptions.h:92-101`, `CGContracts.cpp:1914` |
| CLANG-232 | `FinishViolationInfo` factored out but the 47-line inline original in `emitCheckForSemantic` never deleted; helper comment calls the duplication a design | `CGContracts.cpp:752` |
| CLANG-233 | Four sanitizer semantic-descriptor emitters each carry a private copy of the 3-value wire enum (ASan/TSan/MSan/UBSan*); TSan/MSan bodies identical | `CodeGenModule.cpp:3990` |
| CLANG-234 | Orphaned comment about exceptions-disabled shared block sits above `hasLabelBeenSeenInCurrentScope` | `CodeGenFunction.h:459-462` |
| CLANG-235 | `CodeGenFunction.h` now includes `CGDebugInfo.h` (upstream uses only an incomplete type) | `CodeGenFunction.h:18`, `CodeGenFunction.h` |
| CLANG-236 | `CGContracts.h` is an empty header (guard only) included from two places | `CGContracts.h`, `CodeGenFunction.h:17` |
| CLANG-237 | Local-handler and query trampoline builders are ~50-line near-copies (style drift Int32Ty vs SizeTy) | `CGContracts.cpp:598` |
| CLANG-238 | Implicit-guard reaction tail pasted at 5 sites beside `emitImplicitGuardReaction`; 4 paste sites add a dead `Builder.CreateUnreachable()` after `CreateTrap` (which already does it) | `CGContracts.cpp:1064`, `Builder.C` |
| CLANG-239 | `EmitDiv`/`EmitRem` P3100 scaffolding is the same ~35 lines twice | `CGExprScalar.cpp:4484-4513` |
| CLANG-240 | Routed-UBSan SanitizerKind list written twice in Clang CodeGen (plus RUC_* mirror of compiler-rt), no shared array / static_assert | `CodeGenModule.cpp:4138`, `ubsan_diag.cpp` |
| CLANG-241 | `.patched` violation globals rebuilt on every call, never cached (duplicate identical globals per dynamic-dispatch arm) | `CGContracts.cpp:778-781` |
| CLANG-242 | Shared-enforce-block kind count spelled three ways (array[4], assert <4, assert <3, 3-kind loop) | `CGContracts.cpp:174`, `CodeGenFunction.cpp:505` |
| CLANG-243 | Internal plan labels (`Task N.N`, `CL1`/`CL2`) and `p3100-check-table.md` reference in CodeGen comments; more sites than the source listed | `CGContracts.cpp:1213`, `CodeGenFunction.cpp:884` |
| CLANG-244 | emitContractDataBlock doc comment narrates the fixed exception-path bug ("always had it; the exception path did not ...") | `CGContracts.cpp:1747-1752` |
| CLANG-245 | "Keep the historic name for the offset-zero case" narrates history | `CGContracts.cpp:608-609` |
| CLANG-246 | Clang source cites a private `gnu_gcc` commit hash `20eed05e8c4` | `CGCall.cpp:4693-4694`, `CGContracts.cpp:1866` |
| CLANG-247 | `CurrentContractRAII` defined at global namespace with external linkage | `CGContracts.cpp:202` |
| CLANG-248 | Unscoped `enum ContractEmissionStyle { Inline, Shared }` leaks `Inline`/`Shared` into `clang::CodeGen` | `CGContracts.cpp:63-73` |
| CLANG-249 | `EmitPostContracts` declares unused `SmallVector PostContracts` | `CGCall.cpp:4622` |
| CLANG-250 | message-less `assert(CSD)` in EmitPostContracts | `CGCall.cpp:4629` |
| CLANG-251 | EmitPostContracts both scope_exit and explicit `enableDebugInfo()`, and neither saves/restores the prior DisableDebugInfo value | `CGCall.cpp:4663-4664`, `CodeGenFunction.h:2250-2251` |
| CLANG-252 | Content-free `// FIXME: There's got to be more to this.` on ResultNameDecl hunk | `CGExpr.cpp:3706` |
| CLANG-253 | Two loosened upstream CGDebugInfo invariants (cast_or_null on Back, guarded SetCurrentDebugLocation) carry no comment naming the caller that needs them | `CGDebugInfo.cpp:5250-5255` |
| CLANG-254 | CGContracts.cpp banner "This contains code to emit blocks." copied from CGBlocks.cpp | `CGContracts.cpp:9`, `CGContracts.cpp` |
| CLANG-255 | Six unused includes in CGContracts.cpp (ObjC/OpenCL runtime, DeclObjC, ConstantInitBuilder, ScopeExit, SmallSet) | `CGContracts.cpp:17`, `CGContracts.cpp` |
| CLANG-256 | Virtual-contract-wrapper branch bolted before `if (UseVirtualCall)` duplicates `CGCallee::forVirtual` line | `CGExprCXX.cpp:436` |
| CLANG-257 | Dead `MD ? MD->getDeclContext() : nullptr` after MD already dereferenced, two copies | `CGExprCXX.cpp:425`, `CGContracts.cpp:2674` |
| CLANG-258 | Signed-overflow P3100 hook pasted 4x (Mul/Add/Sub/IncDec) and recomputes `hasSan` | `CGExprScalar.cpp:864` |
| CLANG-259 | P3100 shift guard duplicated in EmitShl/EmitShr | `CGExprScalar.cpp:5378-5385` |
| CLANG-260 | Empty then-branch with work in else, driven by side-effecting `EmitImplicitFlowOffReaction` in condition | `CodeGenFunction.cpp:1891-1893` |
| CLANG-261 | `GetCxaEntryPointName` uses `snprintf` into `char Buf[128]` instead of Twine; `<cstdio>` include | `CGContracts.cpp:37` |
| CLANG-262 | `int Linkage` with magic `1` for C linkage in dynamic selector | `CGContracts.cpp:1634`, `StmtCXX.h:1444` |
| CLANG-263 | Dead template `CreateConstantInt` | `CGContracts.cpp:76` |
| CLANG-264 | Commented-out `// assert(!getLangOpts().Exceptions);` | `CGContracts.cpp:2560` |
| CLANG-265 | P3097 banner written `// ===---...` (space), non-LLVM form, 81 columns | `CGContracts.cpp:2601` |
| CLANG-266 | Comment claims a cast; none happens; pointless alias `ViolationArg = CvPtrArg` | `CGContracts.cpp:639-641` |
| CLANG-267 | `CGContractDataDeleter::operator()` leading blank line and redundant `if (Data)` before delete | `CGContracts.cpp:223-226` |
| CLANG-268 | Only `LLVM_FALLTHROUGH` left in clang/lib/CodeGen | `CGContracts.cpp:2410` |
| CLANG-269 | `CGContracts.cpp` listed after `CGCoroutine.cpp`, breaking alphabetical order | `clang/lib/CodeGen/CMakeLists.txt:74-75`, `CGContracts.cpp` |
| CLANG-270 | `Decl::ResultName` has its own unreachable case instead of joining the shared "should not be in declstmts" group where `ContractSpecifier` is | `CGDecl.cpp:110` |
| CLANG-271 | Two `SaveAndRestore` of `CurrentFuncletPad` in one scope; second is a no-op renamed to dodge shadowing | `CGException.cpp:1377` |
| CLANG-272 | Four-line comment between unbraced `if` and its statement, before `else` | `CGExpr.cpp:1757-1764` |
| CLANG-273 | Unbraced `if (ArrayBounds) EmitBoundsCheck` with braced `else if (ContractsP3100)` | `CGExpr.cpp:5208-5210` |
| CLANG-274 | `auto it` (LLVM `It`) and hand-rolled find/assign/insert instead of `insert_or_assign`, with the "(Address is not default-constructible...)" aside | `CGCoroutine.cpp:564-568` |
| CLANG-275 | `GlobalAlias *Alias = ...; (void)Alias;` twice | `CodeGenModule.cpp:7587` |
| CLANG-276 | `bool valid` (LLVM naming `Valid`) | `CodeGenModule.cpp:7597` |
| CLANG-277 | Two comment paragraphs mangled by clang-format need hand rewrap | `CodeGenModule.cpp:3947-3949`, `CodeGenFunction.cpp:884-886` |
| CLANG-278 | Blank line added / removed in upstream code, diff noise | `CodeGenFunction.h`, `CodeGenFunction.cpp` |
| CLANG-279 | Typo "C Languaa Family Parser" introduced into upstream Parser.cpp file banner | `clang/lib/Parse/Parser.cpp:1`, `Parser.cpp` |
| CLANG-280 | `assert(false);` with no message guards a live late-parse call in the lambda hook (aborts in +asserts, runs in NDEBUG) -- decide reachable vs unreachable | `clang/lib/Parse/ParseExprCXX.cpp:1526-1529` |
| CLANG-281 | Debug-scaffold assert `!getReturnType().isNull() && "Should not be null"` after lambda build | `clang/lib/Parse/ParseExprCXX.cpp:1531-1533` |
| CLANG-282 | `Declarator::addLateParsedContract` has zero callers | `clang/include/clang/Sema/DeclSpec.h:2721` |
| CLANG-283 | No-arg `Parser::getContractKeyword()` overload has zero callers | `clang/include/clang/Parse/Parser.h:9159` |
| CLANG-284 | `ContractEnterScopeKind::CES_None` enumerator unused | `clang/include/clang/Parse/Parser.h:9149` |
| CLANG-285 | `ParseContractSpecifierSequence`'s defaulted `QualType TrailingReturnType` never passed; makes the non-null branch of ReturnTypeResolver unreachable | `Parser.h:9177-9179`, `ParseExprCXX.cpp:1474` |
| CLANG-286 | New defaulted `bool AddConst` grafted onto upstream `InitCXXThisScopeForDeclaratorIfRelevant`; no caller passes it | `Parser.h:2774`, `ParseDecl.cpp:7303` |
| CLANG-287 | `ParseLexedFunctionContracts` returns bool, only `return true;`, never read by its 4 callers | `ParseContracts.cpp:886`, `ParseDecl.cpp:2424` |
| CLANG-288 | Orphaned doc comment: two `\brief` lines, first documents a nonexistent "add pre contract" setter, above `getContracts()` | `clang/include/clang/Sema/DeclSpec.h:2717-2719` |
| CLANG-289 | Angle-bracket label caching hand-rolled twice (label path and `cacheAngles` in requires-clause caching, whose comment admits it is "modelled on" the first) | `clang/lib/Parse/ParseContracts.cpp:118-160` |
| CLANG-290 | Specifier tail (requires/attrs/captures/predicate caching) written twice verbatim on both sides of an early return in `LateParseFunctionContractSpecifier` | `ParseContracts.cpp` |
| CLANG-291 | Class-head tentative skip has its own cruder contract grammar (only `pre (` / `pre [[..]] (`), no label/requires/captures, no cross-reference comment; inherited from efcs | `clang/lib/Parse/ParseDeclCXX.cpp:2011-2025` |
| CLANG-292 | Comment cites a gnu_gcc commit hash ("Mirrors gnu_gcc b6648b3d7d4") | `clang/lib/Parse/ParseDecl.cpp:81` |
| CLANG-293 | Remaining `unsigned ScopeFlags` locals would silently drop a Scope bit >31 (ContractAssertScope is bit 32); mixed pattern | `ParseStmt.cpp:1800`, `ParseExprCXX.cpp:1468` |
| CLANG-294 | Upstream comment rewrapped worse ("we don't need" / "to keep any of this information.") | `clang/lib/Parse/ParseDeclCXX.cpp:4453-4454` |
| CLANG-295 | Doc comment re-added in .cpp duplicating Parser.h, on an upstream function we don't modify | `ParseDeclCXX.cpp:4274-4275`, `Parser.h:2999` |
| CLANG-296 | Braces added around single upstream statement, no other change | `clang/lib/Parse/ParseDecl.cpp:7056-7058` |
| CLANG-297 | Blank line inserted between upstream `init-declarator` comment and the `kw_requires` test it documents | `ParseDecl.cpp:2493-2495` |
| CLANG-298 | Three stray inserted blank lines with no change | `ParseDecl.cpp:2403`, `ParseExprCXX.cpp:1508` |
| CLANG-299 | 12-line upstream `D.AddTypeInfo(getFunction(...))` call reflowed by clang-format, args unchanged | `ParseDecl.cpp:7561-7571` |
| CLANG-300 | `if (!LE) { return Lambda; }` braces on single statement | `ParseExprCXX.cpp:1522-1524` |
| CLANG-301 | Four `Ident_pre/post/__pre/__post` are public and 6000+ lines from their natural home next to private `Ident_sealed/final`; no user outside lib/Parse | `Parser.h:9142-9146` |
| CLANG-302 | `Declarator::Contracts`, `LateParsedContracts`, `ContractsAreLateParsed` made public via inserted `public:`/`private:` and written directly (`D.Contracts`, `D.LateParsedContracts`) despite accessors | `DeclSpec.h:2026-2041`, `ParseExprCXX.cpp:1475-1480` |
| CLANG-303 | Contracts block in Parser.h is appended after tentative-parsing `///@}` with an unclosed `//===---` half-banner, not a `\name`/`///@{` group | `Parser.h:9138-9195`, `Parser.h` |
| CLANG-304 | None of the new Parser.h contract declarations (plus `ParseContractControlUsingDirective`, `LateParsedMethodDeclaration::ContractTokens`) has a `///` comment | `Parser.h:9158-9193`, `Parser.h` |
| CLANG-305 | .cpp grammar doc block names `ParseFunctionContractSpecifierSeq` above `ParseContractSpecifierSequence`; belongs in Parser.h | `ParseContracts.cpp:405`, `Parser.h` |
| CLANG-306 | Parameter names differ between Parser.h and ParseContracts.cpp for the four late-parse entry points (last one inverted, third param renamed) | `Parser.h:9187-9192`, `ParseContracts.cpp:75` |
| CLANG-307 | Two copy-paste comments from ParseLexedMethodDeclaration ("Parse the default argument...", "Parse the exception-specification.") | `ParseContracts.cpp:899` |
| CLANG-308 | `SourceRange ContractRange` set four times, never read (no warning because SourceRange is a record) | `ParseContracts.cpp:104` |
| CLANG-309 | `std::optional<FunctionScopeRAII> PopFnContext` in ParseContractSpecifierSequence never emplaced (paste from ParseLexedFunctionContracts) | `ParseContracts.cpp:478` |
| CLANG-310 | `kw__ContractAssert` and `kw_contract_assert` statement cases are identical and ~194 lines apart in one switch | `clang/lib/Parse/ParseStmt.cpp:161` |
| CLANG-311 | Comment says "C++20 contract-assert-statement"; it is C++26 | `ParseStmt.cpp:355` |
| CLANG-312 | Seven asserts in our Parse hunks carry no message | `ParseContracts.cpp:468`, `ParseDecl.cpp:2326` |
| CLANG-313 | `assert(LateParsedContracts.empty() && ...)` immediately followed by `LateParsedContracts.clear()` -- one or the other | `clang/include/clang/Sema/DeclSpec.h:2199-2200`, `LateParsedContracts.c` |
| CLANG-314 | `ParseContractControlUsingDirective` is a ~30/38-line copy of `ParseUsingDirective` | `ParseDeclCXX.cpp:554-591` |
| CLANG-315 | `NamespcName`/`IdentLoc` initialisers dead (unconditionally overwritten after early returns) | `ParseDeclCXX.cpp:568-569` |
| CLANG-316 | Three error-return conventions in ParseContracts.cpp (false-on-error swallowed by void caller; true-on-error in ParsePostconditionCaptures, itself inconsistent; always-true) | `ParseContracts.cpp:75-81`, `ParseContracts.cpp` |
| CLANG-317 | Attribute/capture/predicate caching discards ConsumeAndStoreUntil's result while label/requires paths check it | `ParseContracts.cpp:176` |
| CLANG-318 | Parameter named `Token` shadows type `clang::Token` | `ParseContracts.cpp:36`, `Parser.h:9158` |
| CLANG-319 | "we've may be using contract as an extension" garbled | `ParseContracts.cpp:50` |
| CLANG-320 | `isFunctionContractKeyword` spelled as `value_or(Assert) != Assert` double negative through a sentinel | `Parser.h:9165-9168` |
| CLANG-321 | Two different RAII objects both named `ContractScope`, second shadows first | `ParseContracts.cpp:673` |
| CLANG-322 | `if (isFunctionContractKeyword(Tok) && Delayed) {` -- single-statement braces, cheap bool tested second | `clang/lib/Parse/ParseDecl.cpp:7512` |
| CLANG-323 | Only use of no-arg `isFunctionContractKeyword()`; all others pass `Tok` | `ParseDeclCXX.cpp:2011`, `Parser.h:9162` |
| CLANG-324 | Stray `u` after closing `//===---===//` banner in ASTReaderDecl.cpp | `clang/lib/Serialization/ASTReaderDecl.cpp:142`, `ASTReaderDecl.cpp` |
| CLANG-325 | ~90 lines of dead `[[maybe_unused]]` violation-descriptor code in ASTContext.cpp (enum, 2 Get* fns, 2 structs, table, 2 Create* incl. misspelled `CreateBuiltinContractDestriptorTable`, same record name twice) | `ASTContext.cpp:10300-10420`, `ASTContext.cpp` |
| CLANG-326 | Contract AST-matcher doc comments pasted from unrelated matchers / wrong examples (hasResultName "using shadow", forEachContract "method overridden", contractSpecifierDecl heading, isContractAssert "postcondition", isPostcondition example has no post, hasName("b") vs `r`, "whos") | `ASTMatchers.h:2919` |
| CLANG-327 | LValueExprEvaluator::VisitResultNameDecl: dead commented `return` after return, question-comment, assert after use, leading blank line | `ExprConstant.cpp:9919-9939` |
| CLANG-328 | Dead `enum class ContractInstantiation`; write-only `CallStackFrame::ResultValue`; pointless `((void)LastValue);` | `DeclCXX.h:4693`, `ExprConstant.cpp:560` |
| CLANG-329 | VisitDeclaratorDecl read/write wrap the single hasExtInfo bit in BitsPacker/BitsUnpacker (upstream is a plain push_back); stale `// hasExtInfo` comment | `ASTWriterDecl.cpp:763-765`, `ASTReaderDecl.cpp:926-929` |
| CLANG-330 | Orphaned is_constant_evaluated comment in VarDecl::recheckForConstantInitialization sits over unrelated assert; no blank line before isEscapingByref | `Decl.cpp:2693-2699` |
| CLANG-331 | Pre/post filter predicate and filter-range typedef duplicated in FunctionDecl and ContractSpecifierDecl | `Decl.h:3313`, `Decl.cpp:3836-3848` |
| CLANG-332 | Violation-object field layout written 3x in ASTContext (block comment, FieldInfo array, string `if Name ==` chain ending in llvm_unreachable) | `ASTContext.cpp:10449` |
| CLANG-333 | Same 4-line P3099 null-message comment verbatim twice | `ASTContext.cpp:10482` |
| CLANG-334 | ensureRuntimeSemantic/ensureCESemantic/ensureCallerSemantic (+ getSemantic) are near-identical query-building pastes | `StmtCXX.cpp:426-433` |
| CLANG-335 | Non-LLVM naming: trailing-underscore members in ContractStmt, UpperCamel free fns GetContractViolationDescriptorType*, `BuildViolationObject` member (x2) | `StmtCXX.h:1168`, `ASTContext.cpp:10309,10325` |
| CLANG-336 | Seven speculative FIXME/TODO/NOTE comments; RAV ContractStmt traversal wedged into ObjC block with dangling FIXME | `StmtCXX.h:1142`, `StmtPrinter.cpp:2921` |
| CLANG-337 | Doc comments describing nonexistent things: `IsInConstificationContext`, `__builtin_source_location()2`, bare `///`, "stores whether any contracts are invalid", two ASTBitCodes entries lacking period | `Expr.h:1297`, `Expr.h:5096` |
| CLANG-338 | Drive-by upstream edits: de-attributed FIXME(EricWF) in isUsualDeallocationFunction, extra parens in assert, TextNodeDumper re-indent, ExprClassification reorder, ~12 whitespace-only hunks | `DeclCXX.cpp:2698`, `Decl.cpp:2665` |
| CLANG-339 | Parameter names differ decl vs def for 5 visitors; ExprConstant's VisitResultNameDecl swaps `E` between params; unused DeclRefExpr param; redundant `clang::` | `ASTReaderDecl.cpp:459`, `ASTWriterDecl.cpp:126` |
| CLANG-340 | Class-body style: redundant second `public:`, friend placement split, `friend class TrailingObjects` vs `friend TrailingObjects`, anchor spelled two ways, `LLVM_PREFERRED_TYPE(unsigned)` on unsigned fields, ContractStmt lacks `///` class doc and accessor docs | `StmtCXX.h:1296,1475`, `DeclCXX.h:4780,4788` |
| CLANG-341 | Assert message names nonexistent class "ContractSpecifierSequence" | `DeclCXX.cpp:4055` |
| CLANG-342 | Public-API names: `hasInventedPlaceholdersTypes` (sb PlaceholderTypes); `ContractAssertBitfields`/`ContractAssertBits` for ContractStmt | `DeclCXX.h:4818`, `DeclCXX.cpp:4101` |
| CLANG-343 | STMT_CXX_CONTRACT inserted mid-StmtCode enum, renumbering later codes (Decl codes correctly appended) | `ASTBitCodes.h:2082` |
| CLANG-344 | `case Decl::ContractSpecifier:` (returns false) placed in the `return true` group with a 4-line excuse comment instead of with the other never-redeclarable cases | `ASTCommon.cpp:407-409` |
| CLANG-345 | Include hygiene: StmtCXX.cpp includes Preprocessor.h (Lexer.h suffices); blank line inserted in ASTContext.cpp sorted include block | `StmtCXX.cpp:19`, `ASTContext.cpp` |
| CLANG-346 | ContractStmt NumAttrs bitfield is 6 bits (max 63) with no check on store | `Stmt.h:958`, `StmtCXX.h:1264,1291` |
| CLANG-347 | Comment added by the CR-21 fix narrates history ("Until 2026-09-20 ...") instead of describing the code | `ExprConstant.cpp:7318-7323` |
| CLANG-348 | Six dead `Sema` contract-scope accessors (`get{First,Last}EnclosedContractScopeForContext`, `getContractScopeForContext`, `getInterveningContractScopes`, `getInterveningFunctionScopesForContracts`, `getFunctionScopeIndexForDeclaration`) plus `ContractScopeRecord::getFunctionContext` | `SemaContract.cpp` |
| CLANG-349 | Public `Sema::ContractAddedConstToCXXThis` never read or written | `Sema.h:8743` |
| CLANG-350 | `ContractScopeRecord::StartFunctionIndex`, `HadNoFunctionScope`, `FunctionScopeStartAtPush` written, never read | -- |
| CLANG-351 | Debug routine `WalkUpContractScopesTest` in public `Sema` interface; only call commented out | `Sema.h:3376`, `SemaContract.cpp:3416` |
| CLANG-352 | `getContractScopes()` is a pure pass-through to `getAllContractScopes()` | -- |
| CLANG-353 | `Scope::isContractScope()`/`setIsContractScope()` dead and duplicate `isContractAssertScope()` | `Scope.h:328` |
| CLANG-354 | `Scope::AddFlags` has no callers | `Scope.h:702`, `Scope.cpp:137` |
| CLANG-355 | Dead `Capture::setIsCapturedAcrossContract(bool value = true)` returning `bool` | `ScopeInfo.h:703` |
| CLANG-356 | `SemaTemplateInstantiate.cpp` diff is two undefined, uncalled declarations (`TransformResultNameDecl`, `RebuildResultName`) plus a stray blank line | `SemaTemplateInstantiate.cpp:1555`, `SemaTemplateInstantiate.cpp` |
| CLANG-357 | By-reference-capture constification open-coded in 5 (6 with `this`) places | `SemaExpr.cpp:20022`, `SemaDecl.cpp:16580` |
| CLANG-358 | `[dcl.contract.func]/9` rationale written three times, diverged; dated core-issue reference inside upstream `MarkFunctionReferenced` | `Sema.h:3345`, `SemaExpr.cpp:19344` |
| CLANG-359 | Stray characters typed into two upstream comments (`// type.f`, `[temp.dep.expr]p3:u`) | `SemaExpr.cpp:20987`, `temp.dep.exp` |
| CLANG-360 | Commented-out `TypeWasSetByLambdaCapture` lines in `BuildDeclarationNameExpr` | `SemaExpr.cpp:3494` |
| CLANG-361 | `TransformContractStmt` pack-capture path builds `PostconditionCaptureDecl`/`DeclStmt` inline, bypassing `getDerived().Rebuild*` | `TreeTransform.h:9333` |
| CLANG-362 | `RebuildContractStmt` doc comment is `///` + two empty `//`, no boilerplate; `RebuildContractSpecifierDecl` undocumented | `TreeTransform.h:1634-1636` |
| CLANG-363 | Message-free assert in `TransformContractStmt` | `TreeTransform.h:9238` |
| CLANG-364 | U+2014 em dash in a comment | `TreeTransform.h:9251` |
| CLANG-365 | Contract policy in upstream files (`CheckHandleContractViolation`, `InstantiateFunctionContractsOnUse`, `ActOnContractControlUsingDirective` duplicating `PushUsingDirective`, ctor-pre/dtor-post rule in `BuildImplicitMemberExpr`); string compare against `"std::contracts::contract_violation"` | `SemaDecl.cpp:10244`, `SemaTemplateInstantiateDecl.cpp:5966` |
| CLANG-366 | `// Being declared in an export context is fine.` over no check | `SemaDecl.cpp:10261` |
| CLANG-367 | Four guard styles for "TU has contracts"; `ActOnContractsOnFinishFunctionDecl` guarded at one call site only | `SemaDeclCXX.cpp:11140`, `SemaDecl.cpp:12872` |
| CLANG-368 | `ContractMessage` body indented 4 spaces; `SubjectList<..., "contract_assert">` names only `contract_assert` although attributes also sit on `pre`/`post` | `Attr.td:3834-3838` |
| CLANG-369 | Contract attribute handlers pasted (lowercase unused `st`, shared `Cond`/`CondValue` block for unrelated `Override`/`IncludeSourceText`), message-free asserts, unused `SourceManager.h` include, permanent `TODO`, O(n^2) scan | `SemaStmtAttr.cpp:16`, `SourceManager.h` |
| CLANG-370 | `err_disallowed_duplicate_attribute` `%select` index written bare at two sites; "contract specifier" wording for a statement attribute; sibling diag takes arguments in opposite order | `SemaStmtAttr.cpp:359`, `SemaDeclAttr.cpp:3758` |
| CLANG-371 | Dead enum `{ConstifiedVariable, ConstifiedCXXThis}`; call sites use literals with inconsistent `/*IsMemberExpr*/` comments | `SemaExpr.cpp:14377-14378` |
| CLANG-372 | `isReferenceToNonConstCapture` has three constification oracles, `((void)ScopeIndex)` on a live var, duplicated comment; `ConstificationInfo` at global namespace with dead `isDisabled()` | `SemaExpr.cpp:14280-14320` |
| CLANG-373 | Two `FIXME`s in the constant-initialization path, one a question | `SemaDecl.cpp:15354` |
| CLANG-374 | `FIXME` contradicted by the code below it ("don't know how do reliably check"), and comment says "return an error" over a note | `SemaOverload.cpp:6347-6353` |
| CLANG-375 | `/// Wether we're currently in a contract statement` over an index member | `ScopeInfo.h:181` |
| CLANG-376 | Comments narrating a fix (two copies in `tryCaptureVariable`, `TreeTransform` lambda contracts, `VisitResultNameDecl`) | `SemaExpr.cpp:20236`, `TreeTransform.h:16784-16788` |
| CLANG-377 | Gratuitous non-contract edits to upstream code (getCapture rewrite, `isCaptured != 0`, `assert(Init)`, `Sema &` for `ASTContext &`, `SemaInit.cpp` braces, `assert(!isa<ResultNameDecl>)`, `Scope.cpp` dumpImpl reorder, whitespace hunks) | `ScopeInfo.h:790`, `SemaLambda.cpp:1969` |
| CLANG-378 | Typos in our comments: `whos`, `(or -1 if there was none?)`, empty `///`, `Wether`, `interviening` x2, `initalizer` | `Sema.h:7218`, `ScopeInfo.h:181` |
| CLANG-379 | Malformed citations `[over.call.func]/p3.1`, `[expr.prim.id.unqual]/3+e`, `p2900 [expr.const]p2`, `p2900 [intro.compliance]p2`, `p2900 [basic.contract.func]` | `SemaExprMember.cpp:1905`, `SemaExprCXX.cpp:1116` |
| CLANG-380 | `unsigned ContractScopeIndex` wedged into `FunctionScopeInfo` bitfield run and initialized twice with `-1` | `ScopeInfo.h:183` |
| CLANG-381 | One parameter named `IsConstified`/`InContract`/`IsInContract`, typed `std::optional<ContractTag>` and `ContractTag`; four unused `ContractTag` aliases | `Sema.h:7403`, `SemaExpr.cpp:20205` |
| CLANG-382 | Duplicated comment over divergent conditions in `VisitFunctionDecl`/`VisitCXXMethodDecl` contract copy | `SemaTemplateInstantiateDecl.cpp:3046` |
| CLANG-383 | Same predicate spelled twice in 8 lines | `SemaExpr.cpp:3681-3694` |
| CLANG-384 | Nine-line IIFE with unreachable arm | `SemaLambda.cpp:2023` |
| CLANG-385 | Index loop over `Notes` where file uses range-for | `SemaDecl.cpp:15423` |
| CLANG-386 | `case Stmt::ContractStmtClass:` sets `Cxx1yLoc` with no comment | `SemaDeclCXX.cpp:2330-2332` |
| CLANG-387 | Four lines + `auto` for a conditional initializer | `SemaExprCXX.cpp:1401` |
| CLANG-388 | Named `Capture Cap(...)` then copying `push_back` | `ScopeInfo.h:765` |
| CLANG-389 | Public `Sema` bool gate with no doc comment | `Sema.h:7172` |
| CLANG-390 | Two `isContractAssertionContext` functions answering different questions | `Sema.h:7111` |
| CLANG-391 | Braced `if`, unbraced `else if` | `TreeTransform.h:16808-16813` |
| CLANG-392 | Contract attribute `def`s between `Unavailable` and `DiagnoseIf` | `Attr.td:3811-3841` |
| CLANG-393 | `CheckEquivalentContractSequence` called from both `MergeFunctionDecl` and `MergeCXXFunctionDecl` | `SemaDecl.cpp:4250` |
| CLANG-394 | `LangOptions::ContractEvalSemantic` declared, uninitialised, never read; "pretaining to c++" typo on `ContractOpts` | `LangOptions.h:585` |
| CLANG-395 | Four `constexpr ContractTag` aliases, `InContract` colliding with locals | `ContractOptions.h:45-48` |
| CLANG-396 | Paper numbers spelled D4298/D4299/D4301 vs P in help text, LangOptions, comments | `Options.td:1950`, `LangOptions.def:133` |
| CLANG-397 | Sixth partial umbrella copy (p3850 implies p3100/p4298) re-derived in `SanitizerArgs.cpp`, no pointer from `CompilerInvocation` | `SanitizerArgs.cpp:1498-1505`, `SanitizerArgs.cpp` |
| CLANG-398 | Two "C++26 or later" `-std=` lists still disagree: `wantsCxxContracts` omits `c++26preview`, which `HaveCxx20` in `Clang.cpp` lists | `CommonArgs.cpp:1025-1028`, `Clang.cpp` |
| CLANG-399 | Config-source generator loop pasted twice; the copy in the Precompiled/IR early-return branch is dead | `CompilerInvocation.cpp:3829` |
| CLANG-400 | `-fcontract-evaluation-semantic=` hand-rendered via `Twine` instead of `AddLastArg`; block pasted into the P4299 path reusing `A` | `Clang.cpp:7982` |
| CLANG-401 | Internal plan labels (`Task N.N`, `CL2`/`CL3`) in driver/codegen option sources | `SanitizerArgs.h:39,45`, `SanitizerArgs.cpp:381,467` |
| CLANG-402 | Comments narrating a fixed bug, comparing against GCC, ALL-CAPS emphasis | `CommonArgs.cpp:1018-1024`, `SanitizerArgs.cpp:1495-1497` |
| CLANG-403 | `note_previous_contracts` ships two `<ERROR>` `%select` alternatives | `DiagnosticSemaKinds.td:13146-13147`, `DiagnosticSemaKinds.td:564` |
| CLANG-404 | `err_contract_group_attribute_invalid_group` has a `<cannot-happen-here>` alternative and `\"%1\"` quoting | `DiagnosticSemaKinds.td:13111-13118` |
| CLANG-405 | `err_contract_on_invalid_declaration` is an Error whose text says "ignored" | `DiagnosticParseKinds.td:1778` |
| CLANG-406 | `err_disallowed_duplicate_attribute`/`err_disallow_incompatible_attribute` disagree on name, argument order, indentation | `DiagnosticSemaKinds.td:11608-11612` |
| CLANG-407 | Help text for `-fcontracts-p3290`/`-p3097`/`-p3850` differs between compilers; "C++ Contracts" capitalised | `Options.td:1825`, `LangOptions.def:124-125` |
| CLANG-408 | No-op blank-line hunks in `Builtins.td` and `DiagnosticSemaKinds.td`; blank-line runs inside our block | `clang/include/clang/Basic/Builtins.td`, `DiagnosticSemaKinds.td` |
| CLANG-409 | C-style casts in `ContractOptions.cpp` | `lib/Basic/ContractOptions.cpp`, `ContractOptions.cpp` |
| CLANG-410 | `const_cast<ContractOptions *>(this)` twice inside `initConfig() const` | `ContractOptions.cpp:502` |
| CLANG-411 | Mixed braced/unbraced chains; `TCDriver` vs `D` parameter names between decl and defn | `SanitizerArgs.h:115`, `SanitizerArgs.cpp:1610` |
| CLANG-412 | New members spliced into upstream member runs in `SanitizerArgs.h`/`CodeGenOptions.h`, inline function mid data block | `SanitizerArgs.h`, `CodeGenOptions.h:539` |
| CLANG-413 | `initConfig` defaulted-null parameters advertise a lazy call the body asserts against | `ContractOptions.h:377-378`, `ContractOptions.cpp:473` |
| CLANG-414 | `KEYCONTRACTS` legend wrong (C keywords too), `KEYCONTRACTSP3400` missing from legend | `TokenKinds.def:303` |
| CLANG-415 | `evaluation_semantic_set::all()` spelled as bare `0x1Eu`, uncommented | -- |
| CLANG-416 | Generated `libcxx/include/version` hand-edited with 7 contracts FTMs; generator untouched, synopsis rows missing; `__clang_contracts_p3290` tested twice; `__cpp_lib_assert_can_use_contracts` defined in two places | `libcxx/utils/generate_feature_test_macro_components.py`, `__cassert/assert_contract.h:31-32` |
| CLANG-417 | Deleted blank line between top-level defs in `params.py` | `libcxx/utils/libcxx/test/params.py:134-136`, `params.py` |
| CLANG-418 | Comment after the de-dup still cites the deleted `AsanContractReportPopulator` and libstdc++'s header | `compiler-rt/lib/ubsan/ubsan_diag.cpp:188-191` |
| CLANG-419 | `libcxx/include/contracts` not in libc++ style: no banner, bare `namespace std::contracts` (no versioning namespace), zero `_LIBCPP_HIDE_FROM_ABI`, libstdc++ `_M_` member names, public headers included (the std-version guard landed with CLANG-538), format drift | -- |
| CLANG-420 | LLVM libcontracts stamps `CXA_VENDOR_GCC` in its descriptors while libc++ stamps `CXA_VENDOR_CLANG` | `libcontracts/c_api.c:33`, `libcxx/src/contracts.cpp:130` |
| CLANG-421 | P3290 descriptor/data block built twice (libcontracts `c_api.c` and `libcxx/src/contracts.cpp`); comment names GCC's copy instead | `libcxx/src/contracts.cpp:107`, `c_api.c` |
| CLANG-422 | `libcxx/src/contracts.cpp` has no licence banner, uses `<iostream>`/`std::cerr`, redundant decl, duplicate `using namespace`, `static` in anon namespace | `libcxx/src/contracts.cpp:1`, `libcxx/src/contracts.cpp` |
| CLANG-423 | compiler-rt routing comments are GCC's (keep in sync with `gcc/cp/decl2.cc`, "on GCC", runtime is libstdc++) | `compiler-rt/lib/ubsan/ubsan_diag.cpp:61`, `sanitizer_contract_routing.h:55` |
| CLANG-424 | Internal plan labels (`Task N.N`, `CLn`, `RFn`, `Bug #3`, `Option 2`) in shipping runtime source | `asan_report.cpp:51,60`, `sanitizer_termination.cpp:95` |
| CLANG-425 | `clang/lib/Headers/contracts.h` uses C23 `[[noreturn]]` in a C header; libc++-prefixed include guards and `-*- C++ -*-` in Clang resource headers | `contracts.h:1,12`, `stdcontracts.h:1,12` |
| CLANG-426 | Unconditional `__is_empty_` `const_cast` helper in `view_interface.h` with no comment | `libcxx/include/__ranges/view_interface.h:119-122`, `view_interface.h` |
| CLANG-427 | `source_location` "terrible hack" comment misplaced, typo; `__create_from_pointer` lacks HIDE_FROM_ABI/constexpr/noexcept, takes `const void*`, double `public:` | -- |
| CLANG-428 | libcontracts auto-enable rule duplicated in two CMake files; `llvm/CMakeLists.txt` `LLVM_DEFAULT_RUNTIMES` not updated while `runtimes/CMakeLists.txt`'s is | `runtimes/CMakeLists.txt:47`, `llvm/runtimes/CMakeLists.txt:12-13` |
| CLANG-429 | Upstream `#error` watchdog in `<cassert>` removed instead of moving the `__has_include(<assert.h>)` check into libc++'s `<assert.h>` as it instructed | `assert.h` |
| CLANG-430 | `libcxx/include/__assert` diff is two blank lines only | -- |
| CLANG-431 | Dead `_EvaluationSemantic`; `_DetectionMode`/`_AssertKind` aliases avoidable | -- |
| CLANG-432 | Small style: reserved-range comment attached to `CXA_FIELD_REPORT`; `__ctx` vs `ctx`; `__cxa_find_field_{value,ptr}` lack HIDE_FROM_ABI; `std.cppm.in` order; `operator"" group` spelled with a space; ubsan `contract_wire_` naming; Headers CMakeLists order | `__contracts/abi.h:84-85`, `modules/std.cppm.in:123-124` |
| CLANG-433 | `TsanContractReportCtx::rep` written and never read; populator returns a constant | `compiler-rt/lib/tsan/rtl/tsan_rtl_report.cpp:97-105` |
| CLANG-434 | Eight scratch-named tests remain: `constexpr.cpp`, `debug-info.cpp`, `friendship.cpp`, `initialization.cpp`, `inline-methods.cpp`, `lambda-templ.cpp`, `scope-rules.cpp`, `sfinae-test.cpp` | `constexpr.cpp`, `debug-info.cpp` |
| CLANG-435 | Tests with no prose comment saying what they test | `debug-info.cpp`, `p3097-no-flag.cpp` |
| CLANG-436 | Ten RUN lines pass `-o %t` (and `%libcxx_flags`) with `-fsyntax-only` | -- |
| CLANG-437 | `p3100-flow-off-throw-noexcept-{enforce,observe}.cpp` are one test in two files | -- |
| CLANG-438 | Five tests still carry undefined GCC-ledger labels (`F18`,`F19`,`F20`,`F30`) with bare `gnu_gcc` commit hashes | `contract-constexpr-multi-observe.cpp:7`, `contract-constexpr-observe-masks-enforce.cpp:12` |
| CLANG-439 | `-fcolor-diagnostics` forced in RUN lines for no reason | `nested-lambda-contract-capture-depth.cpp`, `p3098-capture-member-template.cpp` |
| CLANG-440 | `over.call.func.p3.1.cpp` is a one-member standard-clause naming family | `over.call.func.p3.1.cpp` |
| CLANG-441 | `-fcolor-diagnostics` bundled inside the contracts action; mixed quote styles | `params.py:500` |
| CLANG-442 | Six dead entities added to shared `check_assertion.h` (`MatchAnyMessage`, `ContainsMessage`, `MakeAnyMessageMatcher`, `ReplaceWhitespaceAndQuotes`, `MakeContainsMessageMatcher`, `AnyDeathCause`) with copied false comments | `libcxx/test/support/check_assertion.h:92`, `check_assertion.h` |
| CLANG-443 | `REQUIRES: can-test-hardening-assertions-fast` replaced by a hand expansion that drops `libcpp-hardening-mode=fast` | `libcxx/test/support/test.support/test_check_assertion.pass.cpp:9-11` |
| CLANG-444 | Four mechanisms for "this libc++ test does not work with contracts": XFAIL above the banner, UNSUPPORTED printed into a generated test plus bare `# END.`, `__has_keyword(contract_assert)` | `range.chunk.by.iter/decrement.pass.cpp:1`, `libcxx/test/libcxx/module_std.gen.py:21` |
| CLANG-445 | New tests cite the GCC fork's tracker ids, breaking the clang-phase2-deferred.md #17 rule ("every cross-fork citation went") | `OpenBugs/postcondition-undeduced-result.cpp:18`, `OpenBugs/dynamic-selection-late-include.cpp:3` |
| CLANG-446 | Draft paper numbers (D4298, D4299, D4301, D3400R5) cited beside published ones | `p4298-flag.cpp:1`, `p4301-report-noexcept.cpp:1` |
| CLANG-447 | `Runnable/` helper headers unused (`source-location.h`, `event_sequence.h`) or single-use (`contracts-runtime.h`, `contracts.h`, shadowing the real `<contracts.h>` name) | `source-location.h`, `event_sequence.h` |
| CLANG-448 | C suite: 14 unprefixed names vs GCC's prefixed mirrors, two comment styles, five near-duplicate handler-signature files with a loose `{{must have signature}}` pattern, `{{undeclared}}` | -- |
| CLANG-449 | `-fcolor-diagnostics` forced in tests with no colour subject; `-fcontracts` in three RUN-line positions in `Sema/` | `basic.c`, `decl.c` |
| CLANG-450 | `Parser/cxx-contracts.cpp`, `Parser/contract-inline-methods.cpp` have no comment saying what or why | `cxx-contracts.cpp`, `Parser/cxx-contracts.cpp` |
| CLANG-451 | `Modules/contracts.cppm` has no leading comment and trailing whitespace | `Modules/contracts.cpp` |
| CLANG-452 | `constexpr-vbase-lifetime` tests pinned to `-std=c++26` for a C++20 feature; Clang test lacks a note on why a contracts branch adds it | `clang/test/SemaCXX/constexpr-vbase-lifetime.cpp:1` |
| CLANG-453 | `Runnable/` has four failure idioms (`__builtin_abort`, `abort`, `assert`, `return 1`) | -- |
| CLANG-454 | `OpenBugs/address-before-ctor-vbase.cpp` is a passing pin duplicating `SemaCXX/constexpr-vbase-lifetime.cpp` | `OpenBugs/address-before-ctor-vbase.cpp`, `SemaCXX/constexpr-vbase-lifetime.cpp` |
| CLANG-455 | Bare `// LINKAGE:` labels read like FileCheck prefixes | -- |
| CLANG-456 | (unverified) `=` alignment break in `libcxx/test/std/contracts/violation_handler.pass.cpp:27-32` | `libcxx/test/std/contracts/violation_handler.pass.cpp:27-32` |
| CLANG-457 | Three `Runnable/` tests never run anything (`contract-exceptions.cpp` emits an object; `contract-result-name.cpp` has a bare `// TODO: Fix me` main; `p3400-label-library.cpp` pairs `-o %t` with `-fsyntax-only`) | `contract-exceptions.cpp`, `contract-result-name.cpp` |
| CLANG-458 | Misalignment predicate in `EmitImplicitMisalignedGuard` restates the sanitizer's bit test | -- |
| CLANG-459 | (unverified) Comment density in `__contracts/abi.h` vs `contracts_abi.cpp` pure-virtual termini block | `__contracts/abi.h`, `contracts_abi.cpp` |
| CLANG-460 | `P3100 Task N.N (CL2)` labels in CodeGen source (outside 10g/10h; likely 10c's area) | `clang/lib/CodeGen/CodeGenFunction.cpp:884`, `CodeGenModule.cpp:1339` |
| CLANG-461 | Remove the now-unneeded `-Wno-gcc-install-dir-libstdcxx` workarounds (re-verified removable 2026-08-24; wants a full suite run) | `clang/test/Contracts/lit.local.c`, `notadragon_wg21/bin/clang/run.sh:107` |
| CLANG-462 | Test-file whitespace nits "absorbed by the A8 clang-format pass" were not absorbed | `clang/test/Contracts/Runnable/source-location.h:53`, `Runnable/contract-exceptions.cpp` |
| CLANG-463 | Per-contract invalidity instead of whole-sequence `IsInvalid` (approved 2026-09-25, DECISIONS.md D12-D20) | `lib/AST/DeclCXX.cpp:4047-4053` |
| CLANG-464 | Avoid mutating nodes after construction in `setContracts` (maybe `Redeclarable`) (approved 2026-09-25, DECISIONS.md D12-D20) | `lib/AST/DeclCXX.cpp:4068-4086` |
| CLANG-465 | Canonicalize result names at the postcondition level; drop `CanonicalResultName` (approved 2026-09-25, DECISIONS.md D12-D20) | `include/clang/AST/DeclCXX.h:4608-4612` |
| CLANG-466 | Make contract sub-expressions ordinary children for dumping (approved 2026-09-25, DECISIONS.md D12-D20) | `include/clang/AST/ASTNodeTraverser.h:163` |
| CLANG-467 | Replace `DeclRefExpr` `IsConstified`/`IsInContractContext` bits with an evaluation context (approved 2026-09-25, DECISIONS.md D12-D20) | `include/clang/AST/Stmt.h:457,460` |
| CLANG-468 | Drop `Capture::ContractLoc`, rebuild on diagnostic from scope/context (approved 2026-09-25, DECISIONS.md D12-D20) | `include/clang/Sema/ScopeInfo.h:598,641` |
| CLANG-469 | `ContractTag` is a bool with four aliases; replace with distinct enums | `include/clang/Basic/ContractOptions.h:43-48`, `lib/Sema/SemaExpr.cpp:20205,20523` |
| CLANG-471 | Re-evaluating a constant initializer with contracts enabled is expensive; track "contract evaluated/failed" in `EvalStatus` instead (perf) | `lib/Sema/SemaDecl.cpp:15399,15412`, `include/clang/AST/Expr.h:630` |
| CLANG-472 | Replace `EvaluateContracts` parameter threaded through `EvalInfo` with a Sema RAII override (later, per the user 2026-09-25) | `include/clang/AST/Expr.h:758`, `lib/AST/ExprConstant.cpp:5974,22402` |
| CLANG-473 | Keep `contract_assert` parsing separate from `pre`/`post` (approved 2026-09-25, DECISIONS.md D12-D20) | `lib/Parse/ParseContracts.cpp:397-401` |
| CLANG-474 | Rename to `ParseContractAfterKeyword`, pass kind + keyword loc | `lib/Parse/ParseContracts.cpp:577,581` |
| CLANG-475 | `err_contract_result_name_not_allowed` still says "post condition specifier" (two words), inconsistent with CR-27's "postcondition" | `include/clang/Basic/DiagnosticSemaKinds.td:13107-13108` |
| CLANG-476 | CLANG-19 tracker row says "four contract attributes"; only three remain after CR-18 | `open-issues/README.md`, `Attr.td:3811-3837` |
| CLANG-49 | `StmtProfiler::VisitContractStmt` omits the contract kind (and AllowedMask, attributes); no observable effect found, since redeclaration checks compare the kind directly | `clang/lib/AST/StmtProfile.cpp` (`VisitContractStmt`) |
| CLANG-168 | Rename `ContractStmt::getAttrAs<T>()` to `getAttr<T>()`, per cor3ntin (decided 2026-09-25, `p3850impl/DECISIONS.md` D6/G6) | `include/clang/AST/StmtCXX.h` |
| CLANG-169 | Replace the `CONTRACTS_KEYWORD` macro with ordinary `KEYWORD(..., flags)` entries, per cor3ntin (decided 2026-09-25, `p3850impl/DECISIONS.md` D7/G6) | `include/clang/Basic/TokenKinds.def` |
| CLANG-482 | Stale writeup: CLANG-30 still says "see CLANG-29 for whether that should be accepted at all"; DECISIONS.md A1 settled it (reject) | `open-issues/clang-30/` |
| CLANG-483 | `OpenBugs/c-noexcept-semantic-link.c` checks only link and exit status; like GCC-496's mirror, it should check that the handler sees semantic 6 under `noexcept_observe` | `clang/test/Contracts/OpenBugs/c-noexcept-semantic-link.c` |
| CLANG-587 | StmtCanThrow is a partial copy of Sema::canThrow | -- |
| CLANG-588 | facet calls are hand-built in IR, and facet lookup is re-done in CodeGen | -- |
| CLANG-589 | RethrowAnalysis is a permissive allow-list interpreter | -- |
| CLANG-590 | mislabelled argument comment | -- |
| CLANG-591 | P3099 message lookahead duplicates ParseStaticAssertDeclaration | -- |
| CLANG-592 | contract_control directive filtering is spread over three lookup sites | -- |
| CLANG-593 | dead diagnostics and duplicated semantic tables | -- |
| CLANG-594 | `ContractOptions` class comment says group matching is "by specificity"; it is P3595 first-match order | `clang/include/clang/Basic/ContractOptions.h` |
| CLANG-595 | The implicit-capture-used-only-in-a-contract diagnostic words one shape oddly (see fan-out c-b-5) | `clang/lib/Sema/SemaContract.cpp` (`LambdaCaptureChecker`) |
| CLANG-597 | For a generic lambda, the contract implicit-capture error uses the generic "reference to local variable declared in enclosing function" wording instead of the contract-capture wording (noted in the GCC fork's GCC-503) | `clang/lib/Sema/SemaExpr.cpp` |
| CLANG-598 | After a lambda implicit-member-access error in a constructor precondition, Clang adds a follow-on "void not contextually convertible to bool" error | `clang/lib/Sema/SemaContract.cpp` |
| CLANG-600 | The contract capture diagnostic says "captured by reference" for a by-copy capture modified in a contract (DECISIONS.md I2) | `clang/lib/Sema/SemaContract.cpp` |
| CLANG-601 | A parameter named from a local class inside a free function's contract is reported as "declared in enclosing context", not "enclosing function 'f'": the parameter has no function DeclContext yet when the declarator's contract is parsed | `clang/lib/Sema/SemaExpr.cpp` (`diagnoseUncapturableValueReferenceOrBinding`) |
| CLANG-609 | `branch-history/1180-p2900-base-tests/1190-base-open-bug-watch.md` still claims dozens of tests that left `OpenBugs/` when their bug was fixed (e.g. `astimporter-contracts.cpp`, `constify-ref-nttp.cpp`, `Runnable/constify-requires-expr.cpp`); its rationale says it holds watch tests for open bugs only.  Re-home each to the entry of the feature it tests | cleanup | `branch-history/` |
