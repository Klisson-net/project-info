enum colour { red, green, blue };
int channel(enum colour colour) {
  switch (colour) {
    case red: return 0;
    case green: return 1;
    case blue: return 2;
  }
}
