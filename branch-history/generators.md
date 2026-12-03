# Generators

Files a command derives from the tree (branch_history generators.py).
Their content at a generated commit is the command's output, run on that
commit's tree by each entry that declares `regenerates: [<id>]`; their
segments are claimed only to say which entry explains the change.  An
entry claiming a generator's input or output must declare it.

## libcxx-ftm

libc++'s feature-test macros: each paper adds its macro to the
generator's table and reruns it, as an upstream libc++ PR would.

- command : python3 libcxx/utils/generate_feature_test_macro_components.py
- inputs : libcxx/utils/generate_feature_test_macro_components.py
- outputs : libcxx/include/version, libcxx/docs/FeatureTestMacroTable.md, libcxx/test/std/language.support/support.limits/support.limits.general/*.version.compile.pass.cpp
