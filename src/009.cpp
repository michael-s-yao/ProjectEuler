#include<iostream>

int main() {
  int a, b, c, n = 1000;
  for (a = 1; a <= n - 2; a++) {
    for (b = a + 1; b <= n - 1; b++) {
      for (c = b + 1; c <= n; c++) {
        if ((a + b + c == 1000) && (a * a) + (b * b) == (c * c)) {
          std::cout << a * b * c << std::endl;
          return 0;
        }
      }
    }
  }
  return 1;
}
