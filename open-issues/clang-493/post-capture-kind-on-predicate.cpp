// A postcondition that has captures reports assertion_kind::post_capture (6)
// for a failing -- or throwing -- *predicate*.  D3098R3 4.6.1: post_capture is
// only for constructing/destroying the capture; the predicate reports post (2).
// Cause: emitCheckForSemantic sets IsPostCapture = (Post && hasCaptures()) and
// passes it to both the _pf and _ex entry points (and to the rethrow analysis).
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=observe post-capture-kind-on-predicate.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=observe post-capture-kind-on-predicate.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Expect (GCC):  f: kind=2 mode=1 / h: kind=2 mode=2 / g: kind=6 mode=2
// Clang:         f: kind=6 mode=1 / h: kind=6 mode=2 / g: kind=6 mode=2
#include <contracts>
#include <cstdio>
static const char *who = "";
void handle_contract_violation(const std::contracts::contract_violation &v) {
  std::printf("%s: kind=%d mode=%d\n", who, (int)v.kind(), (int)v.detection_mode());
}
struct Bad { Bad(int) { throw 1; } bool ok() const { return true; } };
bool boom(int) { throw 2; }
int f(const int x) post [c = x] (c < 0) { return x; }        // predicate false
int h(const int x) post [c = x] (boom(c)) { return x; }      // predicate throws
int g(const int x) post [c = Bad(x)] (c.ok()) { return x; }  // capture throws
int main() { who = "f"; f(1); who = "h"; h(1); who = "g"; g(1); }
