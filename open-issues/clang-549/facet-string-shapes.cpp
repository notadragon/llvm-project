// g-b: compute_comment / compute_message facets whose result is a valid
// constant `const char*` (or converts to one, which the concept admits) but
// is not literally the address of a whole string literal.
// Expected output, one line per function:
//   comment=[ > 0] message=[msg]   (a)
//   comment=[braced] message=[braced]   (b)
//   comment=[conv] message=[conv]   (c)
//   comment=[] message=[]   (e)
//   comment=[lit] message=[lit]   (d, control)
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p3099 -fcontract-evaluation-semantic=observe facet-string-shapes.cpp -Wl,-rpath,$G/lib64 -lstdc++exp
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3400 -fcontracts-p3099 -fcontract-evaluation-semantic=observe facet-string-shapes.cpp
#include <contracts>
#include <cstdio>

// (a) pointer into the middle of the incoming string: drop the first char.
struct skip1_t {
  using assertion_control_object = skip1_t;
  constexpr const char* compute_comment (const char* c) const { return c ? c + 1 : c; }
  constexpr const char* compute_message (const char* m) const { return m ? m + 1 : m; }
};
constexpr skip1_t skip1{};

// (b) a static array built from a braced list (no STRING_CST).
struct braced_t {
  using assertion_control_object = braced_t;
  static constexpr char txt[] = {'b', 'r', 'a', 'c', 'e', 'd', '\0'};
  constexpr const char* compute_comment (const char*) const { return txt; }
  constexpr const char* compute_message (const char*) const { return txt; }
};
constexpr braced_t braced{};

// (c) result converts to const char* (concept: __is_convertible).
struct cstr { const char* p; constexpr operator const char* () const { return p; } };
struct conv_t {
  using assertion_control_object = conv_t;
  constexpr cstr compute_comment (const char*) const { return {"conv"}; }
  constexpr cstr compute_message (const char*) const { return {"conv"}; }
};
constexpr conv_t conv{};

// (e) the empty string (a redacting facet).
struct empty_t {
  using assertion_control_object = empty_t;
  constexpr const char* compute_comment (const char*) const { return ""; }
  constexpr const char* compute_message (const char*) const { return ""; }
};
constexpr empty_t empty{};

// (d) control: a whole string literal.
struct lit_t {
  using assertion_control_object = lit_t;
  constexpr const char* compute_comment (const char*) const { return "lit"; }
  constexpr const char* compute_message (const char*) const { return "lit"; }
};
constexpr lit_t lit{};

void handle_contract_violation (const std::contracts::contract_violation& v)
{
  std::printf ("comment=[%s] message=[%s]\n", v.comment (),
               v.message () ? v.message () : "(null)");
}
void fa (int x) pre<skip1> (x > 0, "xmsg") {}
void fb (int x) pre<braced> (x > 0, "m") {}
void fc (int x) pre<conv> (x > 0, "m") {}
void fd (int x) pre<lit> (x > 0, "m") {}
void fe (int x) pre<empty> (x > 0, "m") {}
int main () { fa (0); fb (0); fc (0); fe (0); fd (0); }
