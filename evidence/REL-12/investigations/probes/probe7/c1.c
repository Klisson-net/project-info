struct point { int x, y; };
constexpr struct point origin = {0, 1};
static_assert(origin.y == 1);
int main(void) { return 0; }
