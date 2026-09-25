// CLANG-477: -fcontracts-p4298 with a noexcept_* semantic in C emits a call to
// __cxa_contract_violation_pre_noexcept_observe_pf_noexcept, which no library
// defines, so the link fails.
// clang -std=c23 -fcontracts-p4299 -fcontracts-p4298 -fcontract-evaluation-semantic=noexcept_observe c-noexcept-semantic-link.c
int f(int x) _Pre(x > 0) { return x; }
int main(void) { return f(1) - 1; }
