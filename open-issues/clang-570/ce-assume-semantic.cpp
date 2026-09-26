// CLANG-570: under the assume semantic (-fcontracts-allow-assume), constant
// evaluation evaluates the predicate, and a false or non-constant predicate
// makes the evaluation non-constant -- so in a SFINAE context it silently
// becomes a substitution failure.  Ruled in DECISIONS.md I5: a false
// predicate is a violation, or the assertion is ignored; it never merely
// makes the evaluation non-constant.
//
// clang++ -std=c++26 -fcontracts -fcontracts-allow-assume \
//   -fcontract-evaluation-semantic=assume -fsyntax-only ce-assume-semantic.cpp
//   -> errors on a and b ("must be initialized by a constant expression"),
//      and both static_asserts fail (the concepts are false, no contract
//      diagnostic).
//   GCC: clean (assume is treated as ignore in constant evaluation).
constexpr int f (int x) pre (x > 0) { return x; }
int g (int x) { return x; }
constexpr int h (int x) pre (g (x) > 0) { return x; }

constexpr int a = f (-1);          // false predicate
constexpr int b = h (1);           // non-constant predicate

template <int N> struct K {};
template <int V> concept CF = requires { typename K<f (V)>; };
template <int V> concept CH = requires { typename K<h (V)>; };
static_assert (CF<-1>);            // false predicate: silent SFINAE
static_assert (CH<1>);             // non-constant predicate: silent SFINAE
