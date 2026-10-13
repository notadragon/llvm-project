# Open Upstream Bugs

Bugs found during this implementation that reproduce on stock upstream
Clang, independent of anything in this branch. Each links to a
self-contained report-ready writeup plus a reproducer. A row is removed
(and its file deleted) once the bug is fixed on upstream main, regardless
of who fixed it or whether it was ever formally filed.

**LLVM tracks bugs in GitHub Issues**, not Bugzilla -- the move was in late
2021. `bugs.llvm.org` is archived read-only, `llvm.org/PR<n>` redirects to the
migrated issue, and migrated issues carry a `bugzilla` label plus a
"Bugzilla Link" row in their body. Triage is by label (`clang:frontend`,
`clang:codegen`, `confirmed`) rather than by component. The public search API
needs no authentication:

```
curl "https://api.github.com/search/issues?q=repo:llvm/llvm-project+is:issue+<terms>"
```

**Upstream Link** distinguishes three states: a link means an issue exists;
`None found (searched <date>)` means GitHub was actually searched and nothing
matched; `UNKNOWN` means nobody has looked yet. `--` is not used here -- every
row in this table reproduces on stock, so every row is filable, and "no link"
can only mean unfiled. It does mean something in
[`../open-issues/README.md`](../open-issues/README.md), where a
contracts-dependent issue has nothing upstream to link because contracts are
not upstream in Clang.

**A trailing `*` marks an issue we filed ourselves** -- specifically, one
whose GitHub author is our own account, not merely one filed by someone
connected to this work -- as in the GCC fork's table. Nothing here carries one yet: #12658 was filed in 2012 and #211286 by
another reporter, both checked against the issue's author rather than
assumed. The distinction matters once we do file -- on our own issue we can
comment freely and are expected to answer questions, whereas on someone
else's the useful contribution is usually a measurement or a confirmation.

For what is broken on **this branch** right now -- including branch-only
issues that never reproduce upstream, which on the Clang side is most of the
contracts ones -- see
[`../open-issues/README.md`](../open-issues/README.md). That file also carries
the `Next ID` line both directories allocate from.

## Layout: the `clang-NN-` prefix means "do not attach this"

One directory per bug, `clang-NN/`, matching
[the GCC fork's `bug-reports/`](../../gnu_gcc/bug-reports/README.md), and
within it the **filename prefix says whether a file is for upstream or for
us**: an unprefixed name is meant to go on the issue, a prefixed one is
ours. Our numbering is internal -- "CLANG-5" means nothing to anyone
upstream -- so letting it reach a filename someone else reads only invites
confusion about what the number refers to.

**Every file here still carries the prefix**, and that is correct rather
than pending: no Clang writeup has been rewritten into submission form yet,
so none of them designates which files to attach, and marking one "attach
me" on the strength of it being the only reproducer would be a guess. The
prefix comes off a file when a report names it as an attachment.

Note that the two trackers differ here. The GCC fork's reports carry a
Bugzilla field table and an Attachments table with a description per file,
because Bugzilla has both of those as form fields. GitHub Issues has
neither: there is a title, a Markdown body, and files attached by dropping
them in. So the Clang equivalent, when written, is a body to paste rather
than a form to fill -- and Markdown works there, which it does not on
Bugzilla.

## Checking whether a row still belongs here

The removal rule above -- a row goes when upstream fixes it -- has no automatic
trigger: upstream closing an issue is silent from here, and re-running the
reproducers by hand is a thing nobody does. [`verify.sh`](verify.sh) does it
instead. It measures every reproducer against both stock upstream trunk and
this branch, and prints only what has moved since the checked-in baseline in
[`verify-expected.txt`](verify-expected.txt):

```
./verify.sh              # report anything that moved
./verify.sh --record     # re-baseline, then review the git diff
./verify.sh -v CLANG-9   # show the diagnostics behind a moved digest
```

A move in the **stock** column is the event this table cares about. A move in
the **branch** column is a regression or a fix here, and the Status column
should follow it.

Run it after every rebase, once the branch compiler is rebuilt *and* the stock
nightly refreshed -- a stale nightly answers last week's question. The
procedure is `notadragon_wg21`'s
`src/pubs/impl/p3850impl/final-passes/rebase-runbook.md`; the cases and their
flags are in [`verify-cases.txt`](verify-cases.txt). The GCC fork carries the
same script over its own reproducers; keep the two in step.

| Bug | Summary | Status | Upstream Link | Details |
|-----|---------|--------|----------------|---------|
| CLANG-1 | Constant evaluator accepts converting to a virtual base through an object outside its lifetime | Fixed here | None found (searched 2026-09-05) | [clang-01-constexpr-vbase-lifetime.md](clang-01/clang-01-constexpr-vbase-lifetime.md) |
| CLANG-2 | Recovering from an invalid `_Bool` load leaves the invalid bits in place, where GCC coerces to `false` | Open | None found (searched 2026-09-05) | [clang-02-ubsan-bool-recover.md](clang-02/clang-02-ubsan-bool-recover.md) |
| CLANG-5 | Returned object is not destroyed when a local's destructor throws during a return statement | Open | [#12658](https://github.com/llvm/llvm-project/issues/12658) | [clang-05-retval-not-destroyed-on-throwing-cleanup.md](clang-05/clang-05-retval-not-destroyed-on-throwing-cleanup.md) |
| CLANG-8 | `this` accepted in the declaration of an explicit-object member function | Open | None found (searched 2026-09-05) | [clang-08-this-in-xobj-declaration.md](clang-08/clang-08-this-in-xobj-declaration.md) |
| CLANG-9 | Constexpr evaluator accepts forming a non-virtual-base or direct member's address before its non-trivial constructor begins | Open | [#211286](https://github.com/llvm/llvm-project/issues/211286) (partial -- see below) | [clang-09-member-address-before-ctor.md](clang-09/clang-09-member-address-before-ctor.md) |
| CLANG-39 | `typedef int F (int) requires true;` is accepted | Fixed here | None found (searched 2026-09-25) | [clang-39-typedef-requires-clause.md](clang-39/clang-39-typedef-requires-clause.md) |
| CLANG-628 | An out-of-class definition of a member of a class template takes its parameters' top-level cv-qualifiers from the in-class declaration (dependent parameter types) | Open | [#29713](https://github.com/llvm/llvm-project/issues/29713) | [clang-628-param-cv-out-of-class-member.md](clang-628/clang-628-param-cv-out-of-class-member.md) |
| CLANG-664 | The noexcept operator ignores an initializer list's array filler: `noexcept(A{})` is true for `struct A { S s[2]; }` with a potentially-throwing `S::S()` | Fixed here | None found (searched 2026-10-09) | [clang-664-noexcept-array-filler.md](clang-664/clang-664-noexcept-array-filler.md) |
| CLANG-666 | libc++'s clang-tidy plugin registers an empty regex for a module partition with no `ExtraHeader`, so `module_std.gen.py` aborts under a clang-tidy built with assertions | Fixed here | None found (searched 2026-10-09) | [clang-666-libcxx-tidy-empty-regex.md](clang-666/clang-666-libcxx-tidy-empty-regex.md) |
| CLANG-688 | UBSan `vptr` reports a defined `static_cast` downcast performed during construction of the derived object | Open | [#59060](https://github.com/llvm/llvm-project/issues/59060) | [clang-688-ubsan-vptr-downcast-during-construction.md](clang-688/clang-688-ubsan-vptr-downcast-during-construction.md) |
| CLANG-689 | A one-past-the-end pointer converted to a non-virtual base is rejected in constant evaluation | Open | [#43201](https://github.com/llvm/llvm-project/issues/43201) (open); related #223064 | [clang-689-constexpr-past-end-nonvirtual-base.md](clang-689/clang-689-constexpr-past-end-nonvirtual-base.md) |
