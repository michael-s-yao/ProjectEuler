#include<iostream>

bool is_prime(int& n) {
  if (n <= 1)
    return false;
  else if (n == 2)
    return true;
  else if (n % 2 == 0)
    return false;
  for (int i = 3; i * i <= n; i += 2)
    if (n % i == 0)
      return false;
  return true;
}

int main() {
  const int maxn = 1000000;
  int product = 1, p = 2;
  while (product * p <= maxn) {
    if (is_prime(p))
      product *= p;
    p++;
  }
  std::cout << product << std::endl;
  return 0;
}
