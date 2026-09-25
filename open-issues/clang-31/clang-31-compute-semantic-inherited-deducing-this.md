# CLANG-31: An inherited deducing-this template `compute_semantic` is silently ignored

**Kind:** defect (wrong semantic)
**Status:** Open -- found 2026-09-25 (review round #12, B-misc#45)
**Affects:** `-fcontracts-p3400`, a label whose `compute_semantic` is a
member template -- with an explicit object parameter (`template <class Self>
... (this const Self&, evaluation_semantic)`), inherited or declared directly,
or an implicit-object template whose semantic parameter is not deduced
**Workaround:** declare `compute_semantic` as a non-template member taking
`evaluation_semantic` by value
**GCC:** same defect for the deducing-this shape; GCC handles the
implicit-object template

## Symptom

[`compute-semantic-inherited-deducing-this.cpp`](compute-semantic-inherited-deducing-this.cpp)
`static_assert`s both `semantic_computation_label<derived_t>` and that
`derived.compute_semantic(enforce) == observe` constant-evaluates.  No
diagnostic; the facet is ignored, `enforce` stands, and the program aborts
(rc 134).

Measured variants, all silently ignored the same way: the template declared
directly in the label, the object parameter by value (`this S`), and an
implicit-object `template <class T = int> ... (evaluation_semantic) const`,
inherited or not.  A non-template inherited `compute_semantic` works.

## Cause

`callLabelMethod` (`clang/lib/Sema/SemaContract.cpp`): for a template the
member reference is an `UnresolvedMemberExpr`, so there is no `FunctionDecl`
and the argument's type falls back to `unsigned char`.  `unsigned char` does
not convert to the scoped enum `evaluation_semantic`, so `BuildCallExpr`
fails inside the `SFINAETrap`, and the `-1` return is read as "no facet".
(When the semantic parameter is `auto`, deduction succeeds and the body is
rejected instead -- the CLANG-25 generic shape.)  The CLANG-25 fix (build the
argument as an `evaluation_semantic` prvalue) fixes this too.

## Watch test

`clang/test/Contracts/OpenBugs/compute-semantic-inherited-deducing-this.cpp`
(XFAIL), mirrored in the GCC fork.
