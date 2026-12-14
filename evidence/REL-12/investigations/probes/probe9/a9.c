int main(void) {
  int x = 0;
[[maybe_unused]] unused_label:
  x++;
  return x - 1;
}
