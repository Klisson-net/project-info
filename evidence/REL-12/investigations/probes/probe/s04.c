[[reproducible]] static int twice(int x) { return 2 * x; }
[[unsequenced]] static int square(int x) { return x * x; }
int main(void) { return twice(0) + square(0); }
