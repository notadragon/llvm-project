//===--- SemaContract.cpp - Semantic Analysis for C++ Contracts -----------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
//  This file implements semantic analysis for C++ contracts.
//
//  Contract assertions are parsed and their predicates checked, but nothing
//  is built from them yet: a contract is neither attached to its function
//  nor evaluated.
//
//===----------------------------------------------------------------------===//

#include "clang/AST/ASTContext.h"
#include "clang/AST/Decl.h"
#include "clang/AST/ExprCXX.h"
#include "clang/AST/Stmt.h"
#include "clang/Sema/Scope.h"
#include "clang/Sema/Sema.h"

using namespace clang;

StmtResult Sema::ActOnContractAssert(ContractKind CK, SourceLocation KeywordLoc,
                                     Expr *Cond,
                                     ContractResultBindingDecl *RND,
                                     ParsedAttributes &Attrs,
                                     ContractStmtParts Parts) {
  // Code generation rejects a translation unit with contracts, which this
  // discards (CodeGenModule::Release).
  if (Context.FirstDiscardedContractLoc.isInvalid())
    Context.FirstDiscardedContractLoc = KeywordLoc;
  // A contract_assert is a statement, so it leaves one behind, which does
  // nothing.
  if (CK == ContractKind::Assert)
    return new (Context) NullStmt(KeywordLoc);
  return StmtEmpty();
}

VarDecl *Sema::ActOnResultNameDeclarator(ContractKind CK, Scope *S,
                                         QualType RetType,
                                         SourceLocation IDLoc,
                                         IdentifierInfo *II,
                                         unsigned FunctionScopeDepth) {
  assert(II && "a result name has an identifier");
  // A contract_assert or a precondition has no result, nor has a function
  // returning void; an undeduced return type is deduced only from the body.
  if (RetType.isNull() || RetType->isVoidType())
    RetType = Context.IntTy;
  else if (RetType->isUndeducedAutoType() && !RetType->isDependentType())
    RetType = Context.getAutoType(DeducedKind::DeducedAsDependent, QualType(),
                                  AutoTypeKeyword::Auto);
  RetType.addConst();
  auto *New = VarDecl::Create(Context, CurContext, IDLoc, IDLoc, II, RetType,
                              Context.getTrivialTypeSourceInfo(RetType, IDLoc),
                              SC_None);
  New->setImplicit();
  New->setReferenced();
  if (S)
    PushOnScopeChains(New, S, /*AddToContext=*/false);
  return New;
}

ExprResult Sema::ActOnContractAssertCondition(Expr *Cond) {
  if (Cond->isTypeDependent())
    return ActOnFinishFullExpr(Cond, Cond->getExprLoc(),
                               /*DiscardedValue=*/false);
  ConditionResult Res =
      ActOnCondition(getCurScope(), Cond->getExprLoc(), Cond,
                     Sema::ConditionKind::Boolean, /*MissingOK=*/false);
  if (Res.isInvalid())
    return ExprError();
  return Res.get().second;
}

ContractSpecifierDecl *
Sema::ActOnFinishContractSpecifierSequence(ArrayRef<ContractStmt *> Contracts,
                                           SourceLocation Loc) {
  return nullptr;
}

ContractStmt *Sema::BuildInvalidContractStmt(ContractKind CK,
                                             SourceLocation KeywordLoc) {
  return nullptr;
}

Expr *Sema::BuildInvalidContractCondition(SourceLocation Begin,
                                          SourceLocation End) {
  ExprResult Recovery = CreateRecoveryExpr(Begin, End, {}, Context.BoolTy);
  if (Recovery.isUsable())
    return Recovery.get();
  return CXXBoolLiteralExpr::Create(Context, true, Context.BoolTy, Begin);
}

void Sema::ActOnLateParsedFunctionContracts(FunctionDecl *FD,
                                            bool IsDefinition) {}
