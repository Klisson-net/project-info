int f(int x) { int r = 0; switch (x) { case 1: r = 1; case 2: r += 2; break; default: break; } return r; }
int main(void) { return f(1) == 3 ? 0 : 1; }
