#include<iostream>

uint64_t gcd(uint64_t a, uint64_t b) {
  uint64_t tmp = b;
  while (b != 0) {
    tmp = b;
    b = a % b;
    a = tmp;
  }
  return a;
}

int main() {
  const uint64_t maxd = 12000;
  uint64_t count = 0, low, high;

  for (uint64_t d = 2; d <= maxd; d++)
    if ((low = d / 3 + 1) <= (high = (d - 1) / 2))
      for (uint64_t n = low; n <= high; n++)
        count += (gcd(n, d) == 1);

  std::cout << count << std::endl;
  return 0;
}
