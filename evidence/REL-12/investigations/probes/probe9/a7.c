struct [[nodiscard]] error_info { int code; };
static struct error_info open_file(void) { return (struct error_info){0}; }
int main(void) { open_file(); return 0; }
