struct point { int x, y; };
constexpr struct point origin = {0, 1};
static const int copy = origin.y;
int main(void) { return copy - 1; }
