// CLANG-40: an init-capture pack in a postcondition cannot be expanded in the
// predicate.  Expected: accepted, exit 0.  Actual: "pack expansion does not
// contain any unexpanded parameter packs" for `c...' and for the fold, and
// "'c' does not refer to the name of a parameter pack" for sizeof...(c).
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3098 init-capture-pack-in-predicate.cpp
template <class... A> int sum(A... a) { return (0 + ... + a); }

template <class... T>
int f(T... t) post [...c = t] (r : sum(c...) == 3) { return 0; }

template <class... T>
int g(T... t) post [...c = t] (r : ((c > 0) && ...)) { return 0; }

template <class... T>
int h(T... t) post [...c = t] (r : sizeof...(c) == 2) { return 0; }

int main() {
  f(1, 2);
  g(1, 2);
  h(1, 2);
}
