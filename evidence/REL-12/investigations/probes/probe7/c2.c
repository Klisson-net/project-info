struct point { int x, y; };
constexpr struct point origin = {0, 1};
enum { e = origin.y };
int main(void) { return e - 1; }
