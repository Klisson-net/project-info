static int on_event(int code, void *context) { return code; }
int main(void) { return on_event(0, nullptr); }
