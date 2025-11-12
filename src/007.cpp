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
  uint64_t n = 2, count = 1, target = 10001;
  while (count <= target)
    if (is_prime(n++))
      count++;
  std::cout << n - 1 << std::endl;
  return 0;
}
