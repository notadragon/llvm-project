# CLANG-484: Destructor (and, without aliases, constructor) contracts are evaluated once per variant

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12, c-a-1; also g-b-13)
**Affects:** `-fcontracts`; a destructor with a precondition or postcondition
whose emitted variant calls another variant: a virtual destructor reached
through `delete` (deleting destructor), a class with a virtual base, or any
class when constructor aliases are off (`-mno-constructor-aliases`, which some
targets default to); with aliases off, constructors are affected too
**Workaround:** none short of moving the checks into the body as
`contract_assert`
**GCC:** correct (each assertion evaluated once)

## Symptom

[`dtor-contracts-per-variant.cpp`](dtor-contracts-per-variant.cpp), at
`-fcontracts-p3097 -fcontract-evaluation-semantic=observe`, counts predicate
evaluations for one construction or destruction (expected `pre=1 post=1`):

| CASE | shape | Clang | Clang `-Xclang -mno-constructor-aliases` | GCC |
|---|---|---|---|---|
| 1 | `virtual ~S()`, `delete p` | `pre=2 post=2` | `pre=3 post=3` | `pre=1 post=1` |
| 2 | `struct S : virtual V`, `~S()` | `pre=2 post=2` | `pre=2 post=2` | `pre=1 post=1` |
| 3 | plain class, `~S()` | `pre=1 post=1` | `pre=2 post=2` | `pre=1 post=1` |
| 4 | `struct S : virtual V`, `S()` | `pre=1 post=1` | `pre=1 post=1` | `pre=1 post=1` |
| -- | plain class, `S()` | `pre=1 post=1` | `pre=2 post=2` | `pre=1 post=1` |

(The last row is not in the reproducer: it is the same file's CASE 3 with the
contracts moved to the constructor.)  In CASE 1 the deleting destructor's copy
of the postcondition runs after `operator delete` has freed the object.
g-b-13 found the virtual-base shape independently: `~A () pre (3 == 0)
post (4 == 0)` reports each violation twice (n=6 where GCC reports 4).

## Cause

`CodeGenFunction::GenerateCode` (`clang/lib/CodeGen/CodeGenFunction.cpp`)
emits the preconditions right after `StartFunction`, and
`CodeGenFunction::EmitFunctionEpilog` (`CGCall.cpp`) emits the postconditions
through `EmitPostContractsWithRetvalCleanup`, for every function body it is
asked to generate -- for a constructor or destructor, every variant
`codegenCXXStructor` emits.  In `CGClass.cpp`, `EmitDestructorBody`
implements the deleting variant as a call to the complete one, and the
complete variant as a call to the base one (unless the body is a
function-try-block); `EmitConstructorBody` delegates complete to base when
`IsConstructorDelegationValid` (no virtual bases).  With aliases on, the
complete variant of a plain class is an alias and never generated, which
hides the constructor case and the plain-destructor case; the deleting
destructor and the virtual-base destructor are generated regardless.  Each
delegating variant evaluates the contracts again before and after its call.

Fix direction: emit the contracts only in the variant that runs the
user-written body, and skip them in `Dtor_Deleting` and in a `Dtor_Complete`
or `Ctor_Complete` that delegates.

## Watch test

`clang/test/Contracts/OpenBugs/dtor-contracts-deleting-dtor.cpp`,
`dtor-contracts-virtual-base.cpp`, `dtor-contracts-no-ctor-aliases.cpp` and
`ctor-contracts-no-ctor-aliases.cpp` (each XFAIL), mirrored by the expected
pass `gcc/testsuite/g++.dg/contracts/cpp26/open-bug-dtor-contracts-per-variant.C`
in the GCC fork.
