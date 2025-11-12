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
  uint64_t n = 600851475143, largest_factor;
  for (uint64_t i = 1; i * i <= n; i++)
    if (n % i == 0 and is_prime(i))
      largest_factor = i;
  std::cout << largest_factor << std::endl;
  return 0;
}
