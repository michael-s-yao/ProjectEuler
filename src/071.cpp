#include<iostream>

int main() {
  const uint64_t maxd = 1000000;
  uint64_t bestn = 0, bestd = 1, n;
  for (uint64_t d = 1; d <= maxd; d++)
    if ((n = (3 * d - 1) / 7) * bestd > bestn * d)
      bestn = n, bestd = d;
  std::cout << bestn << std::endl;
  return 0;
}
