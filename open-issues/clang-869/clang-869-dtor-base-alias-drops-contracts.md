# CLANG-869: a destructor made an alias of its base's drops its contract assertions

**Status:** Open -- filed 2026-10-28 (VF2b-Clang); fixed by the same
milestone's feature commit
**Kind:** defect (contract checks silently not evaluated)
**Upstream:** `--` (contracts are not upstream in Clang)
**Affects:** `CodeGenModule::TryEmitBaseDestructorAsAlias`
(`clang/lib/CodeGen/CGCXX.cpp`)
**Workaround:** `-Xclang -mno-constructor-aliases`, or `-O0`
**Measured:** 2026-10-28, this branch's install of `77df37afa80f`, by hand

## Symptom

With constructor aliases on -- which the driver passes on every target but
Darwin -- and optimization, a base-object destructor whose body is empty,
whose members need no destruction and whose one base with a nontrivial
destructor is at offset 0 is emitted as an alias of that base's
base-object destructor (or its uses are replaced by it).  The test,
`FunctionDecl::hasTrivialBody`, looks at the body only, so a destructor
whose contract assertions are evaluated in that body loses them:

```c++
int g;
struct B { virtual ~B(); };
struct D : B { ~D() override pre(g > 0) post(g == 1) {} };
void use() { D d; }
```

`clang++ -std=c++26 -fcontracts -fcontracts-p3097 -O2 -S -emit-llvm`
emits no `_ZN1DD2Ev`; `use()` calls `_ZN1BD2Ev` directly and neither
assertion is ever evaluated.  A non-virtual destructor
(`struct ND : NB { ~ND() post(g == 1); }; ND::~ND() {}`) is affected the
same way.  At `-O0`, or with `-mno-constructor-aliases`, both are checked.

D4405's override shadows (VF2b-Clang) are affected in the same way: an
implicitly defined `struct F : B { int y; }` overriding a `B::~B` with
contract assertions would have no base-object destructor of its own to
analyze.

## Fix

`TryEmitBaseDestructorAsAlias` refuses a destructor any of whose
declarations has contract assertions, and, under `-fcontracts-p4405` with
`-fcontracts-p3097`, one that overrides a destructor with contract
assertions (whose override pairs are analyzed in its own base-object
destructor).  Test: `clang/test/Contracts/dtor-contracts-base-alias.cpp`.
