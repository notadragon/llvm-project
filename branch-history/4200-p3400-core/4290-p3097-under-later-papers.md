---
id: 4290-p3097-under-later-papers
subject: '[clang][contracts][P3097][P3098][P3099][P3400] virtual-function contracts with captures, messages and labels'
depends: [1600-p3097, 3600-p3099, 4000-p3098, 4200-p3400-core]
regenerates: []
fixes: []
---

## Rationale
The tests of P3097's virtual-function contracts that use the papers after
it: postcondition captures (P3098), user messages (P3099) and labels
(P3400).  `1600-p3097` precedes all three, so its own tests use none of
them, and these wait until each exists.

The capture tests are the larger part: a postcondition with captures on a
virtual function is evaluated by the wrapper, which initializes the
captures at its entry and evaluates the predicate after the dispatch, so
`Runnable/p3097-captures*.cpp` pin where the captures are taken and which
object they see -- through multiple and virtual inheritance, nested and
self dispatch, a pure virtual, a qualified call, a pack, an exception from
a capture's initializer -- and `p3097-variadic-call-site.cpp` the same for
the call-site checks a C-variadic function gets instead of a wrapper.
`Runnable/p3097-capture-message.cpp` and `p3097-capture-label.cpp` add a
message and a label to such a postcondition; `Runnable/p3097-label-*.cpp`
put a label on the interface, the override, or both.  The `assume`
semantic's variant is `6000-p3100-core`'s.

## Compile gap
Test files only.  Needs `1600-p3097` for the wrapper, `4000-p3098` for
captures, `3600-p3099` for messages and `4200-p3400-core` for labels; all
precede it.  Like every test here run through the driver, these need
`6900-cross-paper-options`' forwarding of the per-paper options to `-cc1`.

## Contents
- clang/test/Contracts/Runnable/p3097-capture-label.cpp : *
- clang/test/Contracts/Runnable/p3097-capture-message.cpp : *
- clang/test/Contracts/Runnable/p3097-capture-value.cpp : *
- clang/test/Contracts/Runnable/p3097-captures-both.cpp : *
- clang/test/Contracts/Runnable/p3097-captures-exception.cpp : *
- clang/test/Contracts/Runnable/p3097-captures-init-throw.cpp : *
- clang/test/Contracts/Runnable/p3097-captures-multiple-inheritance.cpp : *
- clang/test/Contracts/Runnable/p3097-captures-nested-dispatch.cpp : *
- clang/test/Contracts/Runnable/p3097-captures-pack.cpp : *
- clang/test/Contracts/Runnable/p3097-captures-pure-virtual.cpp : *
- clang/test/Contracts/Runnable/p3097-captures-qualified.cpp : *
- clang/test/Contracts/Runnable/p3097-captures-self-dispatch.cpp : *
- clang/test/Contracts/Runnable/p3097-captures-virtual-inheritance.cpp : *
- clang/test/Contracts/Runnable/p3097-label-both.cpp : *
- clang/test/Contracts/Runnable/p3097-label-implementation.cpp : *
- clang/test/Contracts/Runnable/p3097-label-interface.cpp : *
- clang/test/Contracts/p3097-variadic-call-site.cpp : *
- clang/test/Contracts/Runnable/p3097-captures.cpp : *
