int main(void) {
  double m[2][3] = {{1, 2, 3}, {4, 5, 6}};
  const double (*view)[3] = m;
  double (*writable)[3] = view;
  return (int)writable[0][0];
}
