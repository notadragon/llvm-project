# CLANG-971: the bytecode interpreter reports a PCH variable's observed contract violation again

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-04, the install (`contracts-p3850-working`
`3c2641bbeaa3`)
**Watch test:** `clang/test/Contracts/OpenBugs/bytecode-pch-constexpr-violation-rediagnosed.cpp`
**Found by:** M6b (porting EricWF's `constexpr-pch.cpp`)
**Band:** `1090-p2900-base-sema-constexpr` (constant evaluation of contracts;
the interpreter side, CLANG-617's area)

## Symptom

```
// header, built into a PCH with -fcontract-evaluation-semantic=observe
constexpr int f(int x) pre(x > 0) { return x + 1; }
constexpr int constexpr_var = f(0);
const int const_var = f(0);
inline int inline_var = f(0);
```

Building the PCH warns once per variable (right).  A translation unit that
includes the PCH and uses `const_var` and `inline_var` in constant
expressions warns for them again under
`-fexperimental-new-constant-interpreter`; the default evaluator uses the
values stored in the PCH and warns nothing.

## Expected

No warning in the including translation unit: the violation belongs to the
variable's definition and was reported there.

## Cause (not yet confirmed)

The interpreter evaluates a global's initializer again when it first reads
the variable instead of using the value deserialized with it, and the
report-once set (`ASTContext::ReportedConstexprContractWarnings`) is per
translation unit.
