static int *answer(void) { return &(static int){42}; }
int main(void) { return *answer() - 42; }
