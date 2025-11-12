#include<iostream>

int get_num_factors(int n) {
  int num_factors = 0;
  for (int i = 1; i * i <= n; i++)
    if (n % i == 0)
      num_factors += 1 + (i * i != n);
  return num_factors;
}

int main() {
  int n = 1, num_factors = 500;
  while (get_num_factors((n * (n + 1)) / 2) <= num_factors)
    n++;
  std::cout << (n * (n + 1)) / 2 << std::endl;
  return 0;
}
