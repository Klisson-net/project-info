#define PAIR(T) struct pair_##T { T first; T second; }
static int sum(PAIR(int) pair) { return pair.first + pair.second; }
int main(void) { return 0; }
