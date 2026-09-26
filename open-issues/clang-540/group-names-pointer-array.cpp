// CLANG-540 reproducer.
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=enforce \
//     -fcontract-group-evaluation-semantic=safety:observe group-names-pointer-array.cpp \
//     && ./a.out; ./a.out x
// Expected: both labels satisfy identification_label and name group "safety",
// which is configured observe, so each run prints 1 and exits 0.
// Actual: both runs abort (the group names are never read, so the default
// enforce applies).
#include <contracts>
#include <array>
#include <cstdio>
static int violations = 0;
void handle_contract_violation (const std::contracts::contract_violation&) { ++violations; }
struct ptr_array_t {
  using assertion_control_object = ptr_array_t;
  static constexpr const char* const group_names[] = { "safety" };
};
constexpr ptr_array_t ptr_array{};
struct std_array_t {
  using assertion_control_object = std_array_t;
  static constexpr std::array<const char*, 1> group_names = { "safety" };
};
constexpr std_array_t std_array{};
static_assert (std::contracts::labels::identification_label<ptr_array_t>);
static_assert (std::contracts::labels::identification_label<std_array_t>);
void f (int x) pre<ptr_array> (x > 0) {}
void g (int x) pre<std_array> (x > 0) {}
int main (int argc, char**) { if (argc == 1) f (-1); else g (-1); std::printf ("%d\n", violations); }
