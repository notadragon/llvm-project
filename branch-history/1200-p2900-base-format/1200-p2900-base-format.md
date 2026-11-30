---
id: 1200-p2900-base-format
subject: '[clang][contracts][P2900] clang-format support for contract assertions'
depends: []
regenerates: []
fixes: []
---

## Rationale
clang-format support for the standard contract syntax.  clang-format reads
the contract words by spelling and needs nothing from the base commits'
lexer, parser or Sema, so it depends on none of them.

The parser recognizes a contract keyword only where it can begin a
function-contract-specifier -- after a function declarator's parameter
list and trailing parts -- so `pre` and `post` keep naming variables and
functions everywhere else; contract_assert is reserved and recognized
anywhere.  Recognition is gated like modules are, explicitly on
`Standard`, because clang-format lexes Latest and Auto as C++20.  The
parser reads the gate once, when it is built: after the first pass the
Formatter replaces Auto with the standard it derives from the code, and the
passes for `#if` alternatives must not see contracts switched off.

## Compile gap
None.

## Contents
- clang/lib/Format/ContinuationIndenter.h : *
- clang/lib/Format/ContinuationIndenter.cpp : @isLaterContractSpecifier, @getContractSequenceLength:0, @getContractSequenceLength:2, @contractSequenceFits, @canBreak, @mustBreak, @addTokenOnCurrentLine, @addTokenOnNewLine, @getNewLineColumn
- clang/include/clang/Format/Format.h : *
- clang/lib/Format/Format.cpp : *
- clang/docs/ClangFormatStyleOptions.md : *
- clang/unittests/Format/FormatTestContracts.cpp : *
- clang/unittests/Format/ConfigParseTest.cpp : *
- clang/lib/Format/TokenAnnotator.h : *
- clang/lib/Format/FormatToken.h : #0:0, #0:2, #0:4, #1:0, #2:0, #3:0, #3:2, #3:4, #3:6
- clang/lib/Format/UnwrappedLineParser.h : #0:0, #0:2, #1
- clang/lib/Format/UnwrappedLineParser.cpp : @UnwrappedLineParser, @parseStructuralElement, @tryToParseLambda, @contractsEnabledFor:0, @contractsEnabledFor:2, @getNextNonCommentToken, @canFollowContractKeyword:0, @canFollowContractKeyword:2, @endsFunctionDeclarator, @tryToParseContractAssertion, @parseContractAssertion:0, @parseContractAssertion:2, @markContractResultColon
- clang/lib/Format/TokenAnnotator.cpp : /A contract predicate is an expression/, @splitPenalty, #3:0, #3:2, @spaceRequiredBefore, @mustBreakBefore, #6:0, #6:2
- clang/unittests/Format/TokenAnnotatorTest.cpp : /UnderstandsContractAssertions/
- clang/unittests/Format/CMakeLists.txt : #0:0
