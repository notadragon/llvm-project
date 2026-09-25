// CLANG-23: the rethrowing-local-handler bypass ignores the arguments of the
// calls it follows.  Expected: logged=1.  Actual (bypass on, the default):
// logged=0 -- the handler never runs.
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3400
//     -fcontract-evaluation-semantic=observe rethrow-bypass-ignores-call-arguments.C
#include <contracts>
#include <cstdio>
using std::contracts::contract_violation;
using std::contracts::detection_mode;

static int logged = 0;
int log_it () { ++logged; return 0; }
[[noreturn]] void rethrow_helper (int) { throw; }

struct rethrowing_t {
  using assertion_control_object = rethrowing_t;
  void handle_contract_violation (const contract_violation& v) const {
    if (v.detection_mode () == detection_mode::evaluation_exception)
      rethrow_helper (log_it ());   // THE BUG: log_it () is never considered
  }
};
constexpr rethrowing_t rethrowing{};

bool boom () { throw 42; }
int f (int i) pre<rethrowing> (boom ()) { return i; }

int main () {
  try { f (1); } catch (int) {}
  std::printf ("logged=%d\n", logged);
  return logged == 1 ? 0 : 1;
}
