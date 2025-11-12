#include<iostream>
#include<vector>

uint64_t step(uint64_t n) {
  if (n % 2)
    return (3 * n) + 1;
  return n / 2;
}

size_t compute_collatz_length(uint64_t n) {
  size_t num_steps = 0;
  while (true) {
    if (n == 1)
      break;
    n = step(n);
    num_steps++;
  }
  return num_steps;
}

int main() {
  const uint64_t n = 1000000;
  uint64_t best_n;
  size_t max_length = 0, tmp;

  for (uint64_t i = 1; i < n; i++)
    if ((tmp = compute_collatz_length(i)) > max_length)
      max_length = tmp, best_n = i;

  std::cout << best_n << std::endl;
  return 0;
}
