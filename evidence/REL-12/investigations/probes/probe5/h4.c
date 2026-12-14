#define PAIR(T) struct pair_##T { T first; T second; }
PAIR(int);
static PAIR(int) make_pair(int first, int second) { PAIR(int) p = {first, second}; return p; }
int main(void) { return make_pair(1, 2).first - 1; }
