---
id: 6980-contracts-format-extensions
subject: '[clang][contracts] clang-format support for the contracts extensions'
depends: [1200-p2900-base-format, 1500-p4451, 4000-p3098, 4200-p3400-core, 4600-p4283, 5000-p4299]
regenerates: []
fixes: []
---

## Rationale
clang-format support for the extension syntax, kept apart from the
standard support so that commit reads as P2900 alone.  It comes after every
paper whose syntax it formats.

Labels reuse the template-argument token types, which already balance
`pre<(a > b ? l1 : l2)>`.  A contract requires-clause has its own token
type: the template one would apply RequiresClausePosition, which in LLVM
style forces a line break inside the specifier.

## Compile gap
None.

## Contents
- clang/unittests/Format/FormatTestContractsExtensions.cpp : *
- clang/lib/Format/FormatToken.h : #0:1, #0:3, #1:1, #2:1, #3:1, #3:3, #3:5
- clang/lib/Format/UnwrappedLineParser.h : #0:1
- clang/lib/Format/UnwrappedLineParser.cpp : @contractsEnabledFor:1, @skipBalancedContractGroup, @canFollowContractKeyword:1, @parseContractAssertion:1
- clang/lib/Format/TokenAnnotator.cpp : /P3098: a capture list after a label/, #3:1, #6:1
- clang/lib/Format/ContinuationIndenter.cpp : @getContractSequenceLength:1
- clang/unittests/Format/TokenAnnotatorTest.cpp : /UnderstandsContractExtensions/
- clang/unittests/Format/CMakeLists.txt : #0:1
