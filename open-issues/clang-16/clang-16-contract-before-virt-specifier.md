# CLANG-16: A virt-specifier written after a contract specifier is accepted

**Kind:** defect
**Status:** Open
**Affects:** `-fcontracts -fcontracts-p3097`, C++26 and later; `override` or
`final` written after a function-contract-specifier-seq on a member
declarator
**Workaround:** write the virt-specifier first, which is the well-formed
order and is accepted.

## Symptom

An ill-formed member-declarator is accepted with no diagnostic at all:

```cpp
struct Base { virtual void f(); virtual void g(); };

struct Derived : Base {
  void f() pre(true) override;   // accepted; ill-formed
  void g() pre(true) final;      // accepted; ill-formed
};
```

[class.mem.general]p11.4.1 fixes the order:

```
member-declarator:
  declarator virt-specifier-seq[opt]
      function-contract-specifier-seq[opt] pure-specifier[opt]
  declarator requires-clause function-contract-specifier-seq[opt]
```

so a function-contract-specifier-seq is the last thing before an optional
pure-specifier, and nothing but a pure-specifier may follow it.

## Trigger

Pinned by `clang/test/Contracts/OpenBugs/contract-before-virt-specifier.cpp`,
which is XFAILed and carries the well-formed order as a control -- a
diagnostic written too broadly would take the control with it, and then the
file would fail for the wrong reason.

## The other reversal is handled correctly

A trailing requires-clause after a contract IS rejected, on both our
compilers:

| spelling | our Clang | our GCC |
|---|---|---|
| `pre(x) requires C<T>` | rejected -- "expected function body after function declarator" | rejected -- "expected initializer before 'requires'" |
| `pre(true) override` | **accepted** | rejected -- generic cascade |

So this is specifically the virt-specifier arm of the rule, and only on
Clang.

## No GCC mirror

Our GCC rejects both spellings, as does stock g++ 16.1.0 and 16.2.0 -- so the
verdict is already right there and there would be nothing to watch.  GCC's
diagnostic is a generic cascade ("expected ';' at end of member declaration",
then "'override' does not name a type") rather than a message about
contracts, but since stock behaves identically that wording is upstream's and
not something this branch introduced.

## Why it is open

Found 2026-09-16 while porting our grammar tests onto Chuanqi Xu's
independent Clang contracts implementation, which diagnoses both spellings
with a dedicated message ("virtual specifier 'override' must appear before
contract specifiers").  His implementation is ahead of ours on this rule.

OURS, not upstream's -- contracts do not exist in upstream Clang -- so this is
branch work and there is nothing to file.
