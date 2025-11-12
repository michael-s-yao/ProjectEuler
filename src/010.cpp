#include<iostream>

bool is_prime(uint64_t n) {
  if (n <= 1)
    return false;

  for (uint64_t i = 2; i * i <= n; i++)
    if (n % i == 0)
      return false;
  return true;
}

int main() {
  uint64_t sum = 2, target = 2000000;
  for (uint64_t n = 3; n < target; n += 2)
    sum += is_prime(n) * n;
  std::cout << sum << std::endl;
  return 0;
}
