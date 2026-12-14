struct point { int x, y; };
constexpr struct point origin = {0, 1};
static int table[origin.y + 1];
int main(void) { return table[0]; }
