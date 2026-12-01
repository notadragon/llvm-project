static const char* last_message = nullptr;
void set(const char *p) { last_message = p; }
int main() {
  set("x");
  if (!last_message)
    __builtin_abort();
}
