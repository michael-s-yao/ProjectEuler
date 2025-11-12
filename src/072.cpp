#include<iostream>
#include<vector>

// For a denominator d, the number of reduced proper fractions is given by
// Euler's totient function. So just compute the value of the function and
// sum from d = 2 to d = 1000000.
int main() {
  const uint64_t maxd = 1000000;
  std::vector<uint64_t> phi(maxd + 1);
  for (uint64_t d = 0; d <= maxd; d++)
    phi[d] = d;

  for (uint64_t d = 2; d <= maxd; d++)
    if (phi[d] == d)
      for (uint64_t i = d; i <= maxd; i += d)
        phi[i] -= phi[i] / d;

  uint64_t total = 0;
  for (uint64_t d = 2; d <= maxd; d++)
    total += phi[d];

  std::cout << total << std::endl;
  return 0;
}
