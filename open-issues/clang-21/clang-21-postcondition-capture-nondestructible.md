# CLANG-21: A postcondition capture of a non-destructible type is accepted

**Kind:** defect
**Status:** Open
**Affects:** `-fcontracts-p3098` (and `-fcontracts-p3850`); a `post[p](...)`
capture whose type has an inaccessible or deleted destructor
**Workaround:** none needed for correctness of the check itself -- the
capture's copy is destroyed at the end of the call either way; the missing
diagnostic is the problem, and there is no way to ask for it

## Symptom

A postcondition capture copies the captured entity into an object that lives
for the duration of the call and is destroyed when the call ends.  If that
type is not destructible from the enclosing context, the copy is still
accepted and nothing is said.

```cpp
struct NoDtor {
  int v = 1;
  NoDtor() = default;
  NoDtor(const NoDtor&) = default;
private:
  ~NoDtor() = default;
};
bool ok(int);
void g(NoDtor p) post[p](ok(p.v)) { }   // accepted; should be an error
```

`clang++ -std=c++26 -fcontracts-p3850 -fsyntax-only` exits 0.

## What bounds it

**The copyability half of the same rule IS diagnosed**, and well -- not by a
contracts-specific check but by the ordinary copy-initialization of the
capture:

```
error: call to deleted constructor of 'NoCopy'
   12 | void f(NoCopy p) post[p](ok(p.v)) {}
```

So only destructibility is missing.

**Both the lambda analogue and GCC get it right**, which places the gap on
the contract-capture path specifically rather than on anything shared:

| | non-copyable | non-destructible |
|---|---|---|
| Clang, `post[p]` | diagnosed (copy-init) | **accepted** |
| Clang, lambda `[p]` | diagnosed | diagnosed ("destructor ... is implicitly deleted because field '' has an inaccessible destructor") |
| GCC, `post[p]` | diagnosed | diagnosed ("`~NoDtor()` is private within this context") |
| GCC, lambda `[p]` | diagnosed | diagnosed |

## Cause

Not investigated.  The capture's copy-initialization is performed (that is
what catches the non-copyable case), but nothing marks the destructor
referenced or checks its access, which is what `Sema` does for a lambda
capture.

## Provenance

**Ours, not upstream.**  Postcondition captures are a P3098 feature that
exists only on this branch, so there is nothing on stock Clang to reproduce
against and no `bug-reports/` row.

## How it was found

2026-09-20, while working cor3ntin's CR-25 diagnostic-naming sweep.
`err_postcondition_capture_noncopyable` and
`err_postcondition_capture_nondestructible` both turned out to have zero
references anywhere in `clang/` -- the same shape as the four dead
diagnostics of CR-14.  Probing before deleting them showed the first is
redundant with a better diagnostic and the second is a real gap.  **Both are
left in the tree** rather than deleted, because they are an unimplemented
check and not cruft.

## Coverage owed with the fix

A `-verify` test for the non-destructible capture, with the non-copyable
case alongside it as the control that already passes, and the lambda
equivalent as the cross-check that the two paths agree.  Mirror it on the
GCC side as an expected PASS, per the mirror rule.
