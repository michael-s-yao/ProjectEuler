#include<iostream>

int main() {
  uint64_t n = 20, x = 1, i;
  bool valid;
  while (true) {
    valid = true;
    for (i = 2; i <= n; i++) {
      if (x % i) {
        valid = false;
        break;
      }
    }
    if (valid)
      break;
    x++;
  }
  std::cout << x << std::endl;
  return 0;
}
