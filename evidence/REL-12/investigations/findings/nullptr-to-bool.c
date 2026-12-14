// C23 6.5.17.2 allows a bool to be assigned nullptr (the result is false).
int main(void) {
  bool b = nullptr;
  return b;
}
