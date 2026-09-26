# CLANG-573: `contract_control (e)` is a prvalue of `e`, and its operand need not be constant

**Kind:** defect (rejects valid + accepts invalid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-c-16;
ruled in DECISIONS.md I8)
**Affects:** `-fcontracts-p3400`; any use of an assertion-control-expression
that depends on its value category (`decltype ((...))`, unary `&`), and any
non-constant operand
**Workaround:** bind the value to a `constexpr` variable first
**GCC:** the same on the value category (GCC-581 in that fork); correct on
the operand (rejects non-constant operands)

## Ruling

DECISIONS.md I8 (2026-09-25):

> **Answer:** follow the wording.  where do you see a use of
> unary-expression?  The wording in D3400R5 uses constant-expression.  tell
> me where hte wording diverges from that.

The D3400R5 wording (`D3400R5-mainwording.repo/source/expressions.tex`):
assertion-control-expression is a postfix-expression alternative (D3400R5
[expr.post.general]); [expr.contract.control] defines
`assertion-control-expression: contract_control ( constant-expression )`
and says it "is an lvalue denoting a constexpr object with a deduced type
initialized by its constant-expression" (the operand is manifestly
constant-evaluated).  Clang's acceptance of member access directly after
one (case P below) is therefore right.

## Symptom

[`contract-control-expr.cpp`](contract-control-expr.cpp):

```
decltype ((contract_control (42)))          int      (wording: const int &)   static assertion failed
decltype ((contract_control (make ())))     L        (wording: const L &)     static assertion failed
&contract_control (make ())                 error: taking the address of a temporary object of type 'L'
contract_control (make ()).v                accepted (right)
contract_control (l), contract_control (x + 1)   (l, x not constant)   accepted
```

## Cause

`Parser::ParseCastExpression` (`clang/lib/Parse/ParseExpr.cpp`), case
`tok::kw_contract_control`: parses the operand with
`ParseConstantExpression` (which parses a conditional-expression but does
not require it to be constant; that is left to callers, and there is none
here) and hands the operand back as the result.

Fix direction: keep the postfix placement; build a dedicated node (or reuse
the template-parameter-object machinery) that evaluates the operand as a
manifestly constant-evaluated constant expression, diagnosing a
non-constant one, and yields a const lvalue designating the resulting
constexpr object.

## Watch test

`clang/test/Contracts/OpenBugs/contract-control-lvalue.cpp` (A, B, C) and
`contract-control-nonconstant.cpp` (D, E), both XFAIL, plus the expected
pass `contract-control-postfix.cpp` (P, pinning the postfix placement
through the fix).  Mirrored in the GCC fork by
`g++.dg/contracts/cpp26/open-bug-contract-control-lvalue.C` (xfail,
GCC-581) and the expected passes `open-bug-contract-control-postfix.C` and
`open-bug-contract-control-nonconstant.C`.
