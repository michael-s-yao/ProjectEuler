#include<iostream>

int main() {
  int a = 3, b = 2, c = 1, sum = 2, max_n = 4000000;
  while (a <= max_n) {
    a = b + c;
    sum += ((a % 2 == 0) * a);
    c = b;
    b = a;
  }
  std::cout << sum << std::endl;
  return 0;
}
