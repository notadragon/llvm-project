// CLANG-555: -fcontract-group-evaluation-semantic= splits its argument at the
// first ':', so no P3100 group (every one is "ub:...") can be named.
//
//   clang++ -std=c++26 -fcontracts-p3100 \
//     -fcontract-group-evaluation-semantic=ub:expr.mul.div.by.zero:observe \
//     group-semantic-colon.cpp -stdlib=libc++
//   -> error: contract group name "expr.mul.div.by.zero:observe" is an
//      invalid value
//
// Control (works: reports the violation, prints 0, exits 0):
//   -fcontract-configuration='[{"match":{"kind":"implicit","group":"ub:expr.mul.div.by.zero"},"output":{"semantic":"observe"}}]'
#include <cstdio>
volatile int z = 0;
int main () { int l = 10 / z; std::printf ("%d\n", l); }
