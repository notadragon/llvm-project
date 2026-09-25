# Open Issues on This Branch

What is currently broken on our Clang contracts branch -- whatever its origin.
If you hit something while using this compiler, look here first: a row means
we already know, and tells you whether there is a way around it.

A row is removed, and any file it points to in this directory deleted, as soon
as the issue is **fixed on this branch**. Git history is the record; nothing
is archived in place.

**This file is the only ledger of owed work on this branch.** Every known
defect, deferral and divergence is a row in the first table, and every owed
cleanup (style, comments, dead code, duplication) or task (a missing test, an
owed run, a blocked chore) is a row in the second. Review notes, plans and
research trails written elsewhere are records of reasoning, not lists of work:
an item found there that is not a row here has been lost. Record it here
first, then write anywhere else.

This is a different question from the one
[`../bug-reports/`](../bug-reports/README.md) answers. That directory tracks
bugs that reproduce on **stock upstream** Clang, including ones we have
already fixed here, and a row there survives until *upstream* fixes it. An
upstream bug we have not yet fixed appears in both; its single writeup lives
in `bug-reports/` and the row below links to it.

Contracts are not upstream in Clang, so a contracts-dependent bug has nothing
upstream to reproduce against and is not tracked in `bug-reports/`. Such
issues are branch-only by definition and their writeups live here.

**Next ID:** CLANG-31

## Layout

One directory per issue, `clang-NN/`, the same shape as
[`../bug-reports/`](../bug-reports/README.md) -- so a reader who has learned
one directory has learned the other, and an issue that turns out to
reproduce on stock can move across without being reshaped.

Nothing here is ever attached to anything upstream: a row in this file is
either branch-only or an upstream bug we have not fixed, whose report lives
in `bug-reports/`. So every file here keeps its prefix, and the
prefix-means-do-not-attach rule that governs `bug-reports/` has nothing to
decide in this directory.

IDs come from one sequence per compiler, shared with `bug-reports/` and with
the cleanup and task table, and are never reused. Allocate from the line above and increment it. Both tables
delete rows, so the highest ID visible in either is not a reliable counter.

`--` in the Upstream column means the issue is ours alone with nothing
upstream to link -- for a contracts-dependent issue that is always the case,
since contracts are not upstream in Clang. `None found (searched <date>)`
means GitHub Issues was searched and nothing matched; `UNKNOWN` means nobody
has looked.

**Kind** is one of `defect` (wrong, and we intend to fix it), `deferred`
(known, currently out of scope) or `divergence` (GCC and Clang disagree and
the standard does not clearly settle which is right) in the first table, and
`cleanup` (no behaviour change: style, comments, naming, dead code,
duplication) or `task` (owed work that is neither a defect nor a cleanup) in
the second. A `cleanup` or `task` row needs no writeup, reproducer or watch
test: its **Where** column names the file and symbol, and one line of summary
is enough. A defect row always has a writeup, and a watch test in both
compilers' suites (`clang/test/Contracts/OpenBugs/` here), xfailed per
measured behaviour.

**A new issue is always recorded as `defect` when it is discovered.** It
becomes `deferred` only when the user has explicitly said they do not want to
expand scope far enough to fix it -- never by an agent's own judgement that a
fix looks hard or invasive.

| ID | Symptom | Kind | Upstream | Details |
|----|---------|------|----------|---------|
| CLANG-2 | Under `-fsanitize=bool -fsanitize-recover=bool`, an invalid `_Bool` load keeps its raw bits and reads as true; GCC coerces it to `false` | divergence | None found (searched 2026-09-05) | [../bug-reports/clang-02-ubsan-bool-recover.md](../bug-reports/clang-02/clang-02-ubsan-bool-recover.md) |
| CLANG-5 | A by-value return object is never destroyed when a local's destructor throws after it is built | deferred | [#12658](https://github.com/llvm/llvm-project/issues/12658) | [../bug-reports/clang-05-retval-not-destroyed-on-throwing-cleanup.md](../bug-reports/clang-05/clang-05-retval-not-destroyed-on-throwing-cleanup.md) |
| CLANG-8 | `this` is accepted in the declaration of an explicit-object member function, where it is ill-formed | deferred | None found (searched 2026-09-05) | [../bug-reports/clang-08-this-in-xobj-declaration.md](../bug-reports/clang-08/clang-08-this-in-xobj-declaration.md) |
| CLANG-9 | Constant evaluation accepts forming a member's or non-virtual base's address before its constructor begins | deferred | [#211286](https://github.com/llvm/llvm-project/issues/211286) (partial) | [../bug-reports/clang-09-member-address-before-ctor.md](../bug-reports/clang-09/clang-09-member-address-before-ctor.md) |
| CLANG-12 | Two friend declarations of one function with contradictory contracts are accepted silently | deferred | -- | [clang-12-deferred-friend-contract-mismatch.md](clang-12/clang-12-deferred-friend-contract-mismatch.md) |
| CLANG-18 | The `contractSpecifierDecl` and `resultNameDecl` matchers are missing from the generated `LibASTMatchersReference.html`, so `ast_matchers_updated.test` fails | deferred | -- | [clang-18-astmatchers-reference-not-regenerated.md](clang-18/clang-18-astmatchers-reference-not-regenerated.md) |
| CLANG-19 | The four contract attributes carry no `Documentation`, so `undocumented-attrs.cpp` fails | deferred | -- | [clang-19-contract-attributes-undocumented.md](clang-19/clang-19-contract-attributes-undocumented.md) |
| CLANG-22 | Narrowed: a postcondition is now checked by potential-constant-expression checking unless it binds the result name, but it is still not reached at all when the body cannot be evaluated with unknown arguments -- which a precondition always is | defect | -- | [clang-22-postcondition-skipped-in-potential-constant-check.md](clang-22/clang-22-postcondition-skipped-in-potential-constant-check.md) |
| CLANG-23 | The rethrowing-local-handler bypass (on by default) ignores the arguments of the calls it follows, so `rethrow_helper (log ())` skips the handler and `log ()` never runs | defect | -- | [clang-23-rethrow-bypass-ignores-call-arguments.md](clang-23/clang-23-rethrow-bypass-ignores-call-arguments.md) |
| CLANG-24 | A `const volatile contract_violation&` handler parameter is accepted | defect | -- | [clang-24-violation-handler-cv-param.md](clang-24/clang-24-violation-handler-cv-param.md) |
| CLANG-25 | A `compute_semantic` facet taking `const evaluation_semantic&` fails an assertion, and one taking `auto` is rejected | defect | -- | [clang-25-compute-semantic-reference-or-generic-param.md](clang-25/clang-25-compute-semantic-reference-or-generic-param.md) |
| CLANG-26 | An `allowed_semantics` facet holding a single `evaluation_semantic` is ignored | defect | -- | [clang-26-scalar-allowed-semantics-ignored.md](clang-26/clang-26-scalar-allowed-semantics-ignored.md) |
| CLANG-27 | Two P3400 label errors are reported through `err_typecheck_bool_condition` and print as nonsense | defect | -- | [clang-27-facet-errors-use-wrong-diagnostic.md](clang-27/clang-27-facet-errors-use-wrong-diagnostic.md) |
| CLANG-28 | A substitution failure in a P4283 requires-clause is a hard error instead of "not satisfied" | defect | -- | [clang-28-p4283-substitution-failure-hard-error.md](clang-28/clang-28-p4283-substitution-failure-hard-error.md) |
| CLANG-30 | libc++'s `<contracts>` declares `::handle_contract_violation`, so a `noexcept` handler (explicitly permitted) is rejected | defect | -- | [clang-30-libcxx-declares-violation-handler.md](clang-30/clang-30-libcxx-declares-violation-handler.md) |

## Cleanup and tasks

Owed work that changes no behaviour (`cleanup`) or is not a defect at all
(`task`). Same ID sequence as the table above.

| ID | Summary | Kind | Where |
|----|---------|------|-------|
| CLANG-29 | Decide what a deleted `::handle_contract_violation` should do: Clang accepts it (GCC crashes, GCC-58 in that fork); diagnosing it is probably the most useful answer -- user decision | task | `clang/lib/Sema` (handler validation) |
