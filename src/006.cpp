#include<iostream>

int main() {
  int n = 100, diff = 0;
  for (int x = 1; x <= n; x++) {
    for (int y = x + 1; y <= n; y++) {
      diff += 2 * x * y; 
    }
  }
  std::cout << diff << std::endl;
  return 0;
}
