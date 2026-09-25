// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fcontracts-p3099 -ast-dump -ast-dump-filter f %s | FileCheck --check-prefix=DUMP %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fcontracts-p3099 -ast-list %s | FileCheck --check-prefix=LIST %s
// XFAIL: *

// OPEN BUG (CLANG-47 in this fork's open-issues/): ASTNodeTraverser and
// RecursiveASTVisitor visit only a ContractStmt's result name and condition.
// The message, the label, the postcondition captures and the requires-clause
// are never reached, so -ast-dump omits them and every RecursiveASTVisitor
// client (here -ast-list; also AST matchers, the indexer, refactoring tools)
// cannot see them.  The lambda init-capture `y` is the control: it is listed.
//
// No GCC mirror: the traversal classes have no GCC counterpart.

int f(int x) post [c = x] (r : r == c, "msg") { return [y = x] { return y; }(); }

// DUMP: ContractStmt {{.*}} post
// DUMP-DAG: {{[A-Za-z]+}}Decl {{.*}} c 'int'
// DUMP-DAG: StringLiteral {{.*}} "msg"
// DUMP: CompoundStmt

// LIST: {{^}}f{{$}}
// LIST-DAG: {{^}}c{{$}}
// LIST-DAG: {{^}}y{{$}}
