#define PAIR(T) struct pair_##T { T first; T second; }
static PAIR(int) make_pair(int first, int second) { return (PAIR(int)){first, second}; }
int main(void) { return make_pair(1, 2).first - 1; }
