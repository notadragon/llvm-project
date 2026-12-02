# Scaffolds

Content a generated commit carries that `contracts-p3850-working` does not
have: a stub, a placeholder argument, a "not yet implemented" diagnostic --
whatever lets a commit stand alone before the later commit whose content it
stands in for.  The design is phase2-design.md, "4.7 Scaffolds"; the tool is
`branchhistory/scaffolds.py`.

A scaffold is declared in the entry whose commit applies it, one item per
scaffold, naming the later entry -- its owner -- whose commit drops it:

    ## Scaffolds
    - not-yet-implemented : owner 1150-p2900-base-codegen-handler

The patch is `scaffolds/<entry-id>/<name>.patch`: a unified diff (`git diff`
or `diff -u`, with context) against the generated tree at the declaring
entry's commit -- that commit's content plus any scaffold already active on
the same file, applied in entry order, then in declaration order.

**A scaffold is an overlay, not content.**  The tree at every commit is
still the base plus that commit's and its predecessors' segments; each
scaffold active there -- from its entry up to, not including, its owner --
is applied on top, its hunks placed by their context lines, never by line
number.  The owner's commit simply stops applying it.  So the final tree is
the working head exactly, and fidelity needs no exception.

**The owner must replace it, not just follow it.**  Name the entry whose
content makes the scaffold unnecessary, and say so in both entries' Compile
gap: the declaring entry's says what the scaffold does and who owns it, the
owner's that it drops it.  A scaffold whose owner never touches its files
is a scaffold nobody replaces, which `check` refuses.

`branch_history.py check` (and `generate`'s refusal gate) fails a scaffold
that names no owner, whose owner does not exist or does not come later,
whose owner is the fork-metadata tip or `unknown` (the scaffold would be
left in the final tree), whose owner touches none of its files, whose patch
is missing, malformed or deletes a file, or whose patch stops applying at
any commit it is active in -- a later commit rewriting its context.  A patch
under `scaffolds/` that no entry declares is reported too.  `show ID` lists
the scaffolds an entry declares and the ones it drops.

To write one: reconstruct the file as the declaring commit has it (the
commit on the generated branch, or `apply_segments` over the mapping), edit
a copy, and `diff -U3 --label a/PATH --label b/PATH old new`.  Hunks need
context lines; `\ No newline at end of file` and deletions are refused.
Keep the context to what places the hunk: a commit between the scaffold and
its owner that inserts next to it breaks a wide context, and `check` then
reports the scaffold as not applying at that commit
(`1600-p3097/no-umbrella-option.patch` is `-U1` for that reason).
